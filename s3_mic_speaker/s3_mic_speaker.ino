/*
 * S3 单板采集固件：ICS-43434 麦克风 + MAX98357 功放 -> 板载喇叭
 * （对应 Netlist_Schematic1_2026-09-21.net；协议与 esp32_mic_speaker.ino 一致）
 *
 * 2026-09-21 改用 ESP_I2S 库（IDF5 新驱动）单控制器全双工：
 * 旧版 legacy 双外设(TX主机+RX从机)在 S3 上 TX DMA 会停止送数（线上实测全零），
 * 新驱动一个 I2S 控制器同时 DOUT/DIN，时钟天然同域，无此问题。
 * 2026-09-26 功放重焊后复测通过（400Hz 连续音 + chirp 均可出声）。
 *
 * 协议（半双工轮替，命令与数据不会同时在总线上）：
 *   空闲态：设备只输出 ASCII 状态行（峰值电平等），可接收单字节命令。
 *   'C'     -> 触发一次采集：立即开始录音，同时播放 chirp（200-12000Hz 扫频，
 *              50ms，样本在 chirp_data.h），录满 CHIRP_MS+TAIL_MS 后，
 *              回传一帧二进制数据，然后回到空闲态。
 *   'H'     -> 只播放一次 chirp（人工听筒检查用），不回传数据。
 *   'S'     -> 切换连续采样流（实时波形用）：开启后持续回传麦克风数据，
 *              再次发 'S' 停止；流开启期间 'C' 被拒绝。
 *
 * 流包格式（小端）：A5 5A | u16 seq | u16 n | int16 slot0[n] | u16 crc16
 * 回传帧格式（小端）：A5 5A | u32 seq | u32 t_ms(设备毫秒) | u32 n(样本数) |
 *   int16 samples[n]（48kHz 单声道，ICS-43434 slot0 >> 16） |
 *   u16 crc16（对 meta+samples 计算，CCITT 初值 0xFFFF）
 *
 * 接线（网表：S3 单板，麦克风与功放共享一对 I2S 时钟）：
 *   I2S0 全双工: BCLK=GPIO5  WS=GPIO4  DOUT=GPIO7（-> MAX98357 DIN）
 *                                DIN=GPIO46（<- ICS-43434 SD，L/R=GND，数据在 slot0）
 *   功放 SD_MODE 使能 = GPIO8（高=出声；板上 R3 下拉，上电默认静音）
 *
 * 编译/烧录（模组丝印 N16R8 实测 N8R8，FlashSize 必须给 8M；CDCOnBoot=cdc
 * 让 Serial 走板载 USB-Serial-JTAG，缺了它 USB 口全静默）：
 *   arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=opi,CDCOnBoot=cdc s3_mic_speaker
 *   arduino-cli upload -p COMx --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=opi,CDCOnBoot=cdc s3_mic_speaker
 *
 * 串口 921600。PC 端采集脚本：capture_s3.py（数据落 raw_data/s3/<会话>/）
 */

#include <ESP_I2S.h>
#include "chirp_data.h"

// ---------- 引脚定义（网表） ----------
#define I2S_WS    4
#define I2S_BCLK  5
#define AMP_DIN   7
#define MIC_SD    46
#define AMP_EN    8

// ---------- 参数 ----------
#define SAMPLE_RATE     48000   // 与 chirp 及全部分析脚本一致
#define BLOCK_SAMPLES   256     // 每次处理的帧数（每帧=左右两个 slot）
#define CHIRP_MS        50      // chirp 长度，须与 chirp_data.h 一致
#define TAIL_MS         250     // chirp 放完后继续录制的反射窗口
#define CAPTURE_FRAMES  ((SAMPLE_RATE / 1000) * (CHIRP_MS + TAIL_MS))  // 300ms = 14400 样本
#define STREAM_FRAMES   480     // 连续流每包帧数（10ms @48kHz）

static I2SClass i2s;
static int16_t *capBuf = nullptr;   // CAPTURE_FRAMES 个 int16，约 28.8KB
static uint32_t frameSeq = 0;

// MAX98357 接受 32bit slot（取高 16bit 有效位），与麦克风共用同一种帧格式
static int32_t stereo32[CHIRP_NUM_SAMPLES * 2];

// 读一块双 slot 帧（阻塞），转成 slot0/slot1 的 int16。返回帧数。
static int readBlock(int32_t *raw, int maxFrames) {
  size_t want = (size_t)maxFrames * 2 * sizeof(int32_t);
  size_t got = i2s.readBytes((char *)raw, want);
  return (int)(got / 8);
}

void playChirp() {
  // 把单声道 chirp 复制成左右相同的立体声帧（SD_MODE 高电平时功放输出左声道，两路同值保险）。
  for (int i = 0; i < CHIRP_NUM_SAMPLES; i++) {
    int32_t s = (int32_t)chirp_samples[i] << 16;
    stereo32[2 * i]     = s;
    stereo32[2 * i + 1] = s;
  }
  i2s.write((const void *)stereo32, sizeof(stereo32));
}

// 播放放在独立任务（core0），不阻塞主循环的录音。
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
  static int32_t raw[BLOCK_SAMPLES * 2];
  while (got < CAPTURE_FRAMES) {
    int frames = readBlock(raw, BLOCK_SAMPLES);
    if (got + frames > CAPTURE_FRAMES) frames = CAPTURE_FRAMES - got;
    for (int i = 0; i < frames; i++) {
      // 本板 L/R=GND，实测数据在 slot0（旧双板在 slot1）
      capBuf[got + i] = (int16_t)(raw[2 * i] >> 16);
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

// ---- 连续采样流（'S'/'s' 切换）：10ms 一包，slot0 单声道 48kHz ----
static volatile bool streamRun = false;
static uint16_t streamSeq = 0;

void streamTask(void *) {
  static int32_t raw[STREAM_FRAMES * 2];
  static uint8_t pkt[6 + STREAM_FRAMES * 2 + 2];
  while (streamRun) {
    int frames = readBlock(raw, STREAM_FRAMES);
    if (frames <= 0) continue;
    int16_t *out = (int16_t *)(pkt + 6);
    for (int i = 0; i < frames; i++) out[i] = (int16_t)(raw[2 * i] >> 16);
    uint16_t seq = ++streamSeq;
    pkt[0] = 0xA5; pkt[1] = 0x5A;
    memcpy(pkt + 2, &seq, 2);
    memcpy(pkt + 4, &frames, 2);
    size_t total = 6 + (size_t)frames * 2;
    uint16_t c = crc16(pkt, total);
    pkt[total] = (uint8_t)(c >> 8);
    pkt[total + 1] = (uint8_t)(c & 0xFF);
    Serial.write(pkt, total + 2);   // 不清空输入：'s' 停流命令由 loop() 处理
  }
  vTaskDelete(NULL);
}

void streamToggle() {
  streamRun = !streamRun;
  if (streamRun) {
    xTaskCreatePinnedToCore(streamTask, "stream", 4096, NULL, 1, NULL, 0);
    Serial.println("stream ON");
  } else {
    Serial.println("stream OFF");
  }
}

void i2sBegin(uint8_t dinPin) {
  i2s.setPins(I2S_BCLK, I2S_WS, AMP_DIN, dinPin);
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.printf("ERROR: i2s begin failed (%d)\n", i2s.lastError());
    while (true) delay(1000);
  }
}

void setup() {
  pinMode(AMP_EN, OUTPUT);
  digitalWrite(AMP_EN, HIGH);   // 网表 R3 下拉上电默认静音，固件拉高使能功放
  Serial.begin(921600);
  delay(300);
  Serial.println();
  Serial.println("=== S3 board: chirp capture firmware (ESP_I2S) ===");
  Serial.println("commands: C=capture+frame  H=chirp only  S=stream toggle  idle=1Hz peak monitor");

  i2sBegin(MIC_SD);

  capBuf = (int16_t *)malloc(sizeof(int16_t) * CAPTURE_FRAMES);
  if (capBuf == nullptr) {
    Serial.println("ERROR: capture buffer alloc failed");
    while (true) delay(1000);
  }

  // ICS43434 上电后需要若干时钟周期才能输出有效数据，先读几块丢弃
  static int32_t trash[BLOCK_SAMPLES * 2];
  for (int i = 0; i < 8; i++) {
    readBlock(trash, BLOCK_SAMPLES);
  }
  Serial.println("ready");
}

void loop() {
  // ---- 命令：只在空闲态处理，一次一条 ----
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == 'S' || c == 's') {
      streamToggle();
    } else if (c == 'C' || c == 'c') {
      if (streamRun) { Serial.println("stop stream first (send S)"); }
      else { runCapture(); }   // 采集+回传期间串口输入被丢弃，PC 也不应发命令
    } else if (c == 'H' || c == 'h') {
      playChirp();
      Serial.println("chirp played");
    }
    // 其余字节忽略
  }

  // ---- 连续流开启时，麦克风由流任务独占读取，主循环不碰 I2S ----
  if (streamRun) {
    delay(2);
    return;
  }

  // ---- 空闲监测：读一块麦克风数据，累计峰值，1s 打印一次 ----
  static int32_t raw[BLOCK_SAMPLES * 2];
  int frames = readBlock(raw, BLOCK_SAMPLES);

  static int32_t peakAcc = 0;
  for (int i = 0; i < frames; i++) {
    int32_t x = raw[2 * i] >> 16;   // 数据在 slot0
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
