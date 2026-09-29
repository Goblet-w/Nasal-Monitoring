/*
 * NoSense module 采集固件：ICS43434 麦克风 + MAX98357 功放 -> 0.3W/8Ω 喇叭
 *
 * 协议（半双工轮替，命令与数据不会同时在总线上）：
 *   空闲态：设备只输出 ASCII 状态行（峰值电平等），可接收单字节命令。
 *   'C'     -> 触发一次采集：立即开始录音，同时播放 chirp（200-12000Hz 扫频，
 *              50ms，样本在 chirp_data.h），录满 CHIRP_MS+TAIL_MS 后，
 *              回传一帧二进制数据，然后回到空闲态。
 *   'H'     -> 只播放一次 chirp（人工听筒检查用），不回传数据。
 *
 * 回传帧格式（小端）：
 *   A5 5A | u32 seq | u32 t_ms(设备毫秒) | u32 n(样本数) |
 *   int16 samples[n]（48kHz 单声道，ICS43434 slot1 >> 16） |
 *   u16 crc16（对 meta+samples 计算，CCITT 初值 0xFFFF）
 *
 * PC 端解析靠帧头 + 已知长度 + CRC 定界，收到完整帧前不再发任何命令；
 * 设备在回传期间丢弃串口输入，二者因此可以放心地"一条命令换一帧数据"。
 *
 * 接线（已验证）：
 *   麦克风 I2S0: SCK=GPIO14  WS=GPIO15  SD=GPIO32  L/R=GND  VDD=3V3
 *   功放  I2S1: BCLK=GPIO26  LRC=GPIO25  DIN=GPIO22  VCC=5V  GAIN/SD 悬空
 *
 * Arduino IDE 设置：开发板选 "ESP32 Dev Module"，串口 921600
 */

#include <driver/i2s.h>
#include "chirp_data.h"

// ---------- 引脚定义 ----------
#define MIC_BCLK 14
#define MIC_WS   15
#define MIC_SD   32

#define AMP_BCLK 26
#define AMP_LRC  25
#define AMP_DIN  22

// ---------- 参数 ----------
#define SAMPLE_RATE     48000   // 与 chirp 及全部分析脚本一致
#define BLOCK_SAMPLES   256     // 每次处理的帧数（每帧=左右两个 slot）
#define CHIRP_MS        50      // chirp 长度，须与 chirp_data.h 一致
#define TAIL_MS         250     // chirp 放完后继续录制的反射窗口
#define CAPTURE_FRAMES  ((SAMPLE_RATE / 1000) * (CHIRP_MS + TAIL_MS))  // 300ms = 14400 样本

static int16_t *capBuf = nullptr;   // CAPTURE_FRAMES 个 int16，约 28.8KB
static uint32_t frameSeq = 0;

void micInit() {
  i2s_config_t cfg = {};
  cfg.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX);
  cfg.sample_rate = SAMPLE_RATE;
  cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT;   // ICS43434 输出 24bit，装在 32bit 帧里
  cfg.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
  cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  cfg.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
  cfg.dma_buf_count = 8;
  cfg.dma_buf_len = BLOCK_SAMPLES * 2;               // DMA 以 16bit 为单位计数
  i2s_driver_install(I2S_NUM_0, &cfg, 0, NULL);

  i2s_pin_config_t pins = {};
  pins.mck_io_num = I2S_PIN_NO_CHANGE;   // 不用 MCLK，必须显式置 NO_CHANGE，否则默认占用 GPIO0
  pins.bck_io_num = MIC_BCLK;
  pins.ws_io_num = MIC_WS;
  pins.data_out_num = I2S_PIN_NO_CHANGE;
  pins.data_in_num = MIC_SD;
  i2s_set_pin(I2S_NUM_0, &pins);
}

void ampInit() {
  i2s_config_t cfg = {};
  cfg.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  cfg.sample_rate = SAMPLE_RATE;
  cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  cfg.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
  cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  cfg.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
  cfg.dma_buf_count = 8;
  cfg.dma_buf_len = BLOCK_SAMPLES * 2;
  cfg.tx_desc_auto_clear = true;                     // 缓冲区空时自动发静音，避免杂音
  i2s_driver_install(I2S_NUM_1, &cfg, 0, NULL);

  i2s_pin_config_t pins = {};
  pins.mck_io_num = I2S_PIN_NO_CHANGE;
  pins.bck_io_num = AMP_BCLK;
  pins.ws_io_num = AMP_LRC;
  pins.data_out_num = AMP_DIN;
  pins.data_in_num = I2S_PIN_NO_CHANGE;
  i2s_set_pin(I2S_NUM_1, &pins);
}

void playChirp() {
  // 把单声道 chirp 复制成左右相同的立体声帧（MAX98357 标准 I2S 格式）。
  static int16_t stereo[CHIRP_NUM_SAMPLES * 2];
  for (int i = 0; i < CHIRP_NUM_SAMPLES; i++) {
    stereo[2 * i]     = chirp_samples[i];
    stereo[2 * i + 1] = chirp_samples[i];
  }
  size_t written = 0;
  i2s_write(I2S_NUM_1, stereo, sizeof(stereo), &written, portMAX_DELAY);
  // tx_desc_auto_clear=true 会在 chirp 放完后自动输出静音，供麦克风采集反射。
}

// 播放放在独立任务（core0），不阻塞主循环的 i2s_read 录音。
void chirpTask(void *) {
  playChirp();
  vTaskDelete(NULL);
}

// CRC16-CCITT (poly 0x1021, init 0xFFFF)
static uint16_t crc16(const uint8_t *data, size_t len) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < len; i++) {
    crc ^= (uint16_t)data[i] << 8;
    for (int b = 0; b < 8; b++) {
      crc = (crc & 0x8000) ? (crc << 1) ^ 0x1021 : (crc << 1);
    }
  }
  return crc;
}

// 一边发帧一边丢弃串口输入（理论上 PC 此时不应发任何东西）。
static void serialWriteDraining(const uint8_t *data, size_t len) {
  size_t off = 0;
  while (off < len) {
    while (Serial.available()) { Serial.read(); }
    off += Serial.write(data + off, len - off);
  }
}

// 录满缓冲并回传一帧。返回实际采集的样本数。
static uint32_t runCapture() {
  // 立刻开始播放（后台任务），同时主循环开始录音。
  xTaskCreatePinnedToCore(chirpTask, "chirp", 4096, NULL, 1, NULL, 0);

  uint32_t got = 0;
  int32_t raw[BLOCK_SAMPLES * 2];
  while (got < CAPTURE_FRAMES) {
    size_t br = 0;
    i2s_read(I2S_NUM_0, raw, sizeof(raw), &br, portMAX_DELAY);
    int frames = br / 8;
    if (got + frames > CAPTURE_FRAMES) frames = CAPTURE_FRAMES - got;
    for (int i = 0; i < frames; i++) {
      // ICS43434 是 24bit 装在 32bit 帧里，L/R=GND 时数据在 slot1（实测确认）
      capBuf[got + i] = (int16_t)(raw[2 * i + 1] >> 16);
    }
    got += frames;
  }

  // 发帧：A5 5A | seq | t_ms | n | samples | crc
  uint8_t meta[16];
  meta[0] = 0xA5; meta[1] = 0x5A;
  uint32_t seq = ++frameSeq;
  uint32_t tms = millis();
  memcpy(meta + 2, &seq, 4);
  memcpy(meta + 6, &tms, 4);
  memcpy(meta + 10, &got, 4);

  // 链式 CRC（CCITT, init 0xFFFF）：对 meta(14B) 和 payload 依次更新同一 crc
  uint16_t c = 0xFFFF;
  {
    const uint8_t *d = meta;
    for (size_t i = 0; i < 14; i++) {
      c ^= (uint16_t)d[i] << 8;
      for (int b = 0; b < 8; b++) c = (c & 0x8000) ? (c << 1) ^ 0x1021 : (c << 1);
    }
    const uint8_t *p = (const uint8_t *)capBuf;
    for (size_t i = 0; i < (size_t)got * 2; i++) {
      c ^= (uint16_t)p[i] << 8;
      for (int b = 0; b < 8; b++) c = (c & 0x8000) ? (c << 1) ^ 0x1021 : (c << 1);
    }
  }

  serialWriteDraining(meta, 14);
  serialWriteDraining((const uint8_t *)capBuf, got * 2);
  uint8_t crcBytes[2] = { (uint8_t)(c >> 8), (uint8_t)(c & 0xFF) };
  serialWriteDraining(crcBytes, 2);

  return got;
}

void setup() {
  Serial.begin(921600);
  delay(300);
  Serial.println();
  Serial.println("=== NoSense module: chirp capture firmware ===");
  Serial.println("commands: C=capture+frame  H=chirp only  idle=1Hz peak monitor");

  micInit();
  ampInit();

  capBuf = (int16_t *)malloc(sizeof(int16_t) * CAPTURE_FRAMES);
  if (capBuf == nullptr) {
    Serial.println("ERROR: capture buffer alloc failed");
    while (true) delay(1000);
  }

  // ICS43434 上电后需要若干时钟周期才能输出有效数据，先读几块丢弃
  int32_t trash[BLOCK_SAMPLES * 2];
  size_t br;
  for (int i = 0; i < 8; i++) {
    i2s_read(I2S_NUM_0, trash, sizeof(trash), &br, portMAX_DELAY);
  }
  Serial.println("ready");
}

void loop() {
  // ---- 命令：只在空闲态处理，一次一条 ----
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == 'C' || c == 'c') {
      runCapture();          // 采集+回传期间串口输入被丢弃，PC 也不应发命令
    } else if (c == 'H' || c == 'h') {
      playChirp();
      Serial.println("chirp played");
    }
    // 其余字节忽略
  }

  // ---- 空闲监测：读一块麦克风数据，累计峰值，1s 打印一次 ----
  static int32_t raw[BLOCK_SAMPLES * 2];
  size_t bytesRead = 0;
  i2s_read(I2S_NUM_0, raw, sizeof(raw), &bytesRead, portMAX_DELAY);
  int frames = bytesRead / 8;

  static int32_t peakAcc = 0;
  for (int i = 0; i < frames; i++) {
    int32_t x = raw[2 * i + 1] >> 16;
    if (x < 0) x = -x;
    if (x > peakAcc) peakAcc = x;
  }

  static uint32_t lastLog = 0;
  static uint32_t sampleCount = 0;
  sampleCount += frames;
  uint32_t now = millis();
  if (now - lastLog >= 1000) {
    float dbPeak = 20.0f * log10f((float)peakAcc / 32768.0f + 1e-9f);
    float actualRate = (float)sampleCount * 1000.0f / (now - lastLog);
    Serial.printf("peak=%6.1f dBFS  rate=%6.0f Hz\n", dbPeak, actualRate);
    lastLog = now;
    sampleCount = 0;
    peakAcc = 0;
  }
}
