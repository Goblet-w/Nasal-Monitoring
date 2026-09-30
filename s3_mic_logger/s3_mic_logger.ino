/*
 * S3 单板随身采集固件(无 PC 独立运行)
 * ============================================================
 * 流程:上电 → 提示音3声 → 停5秒(佩戴/摆位) → 自动播chirp+录6条
 *       (每条300ms、间隔1s) → 每条存为一个 WAV 到板载 Flash(LittleFS)
 *       → 长响一声(完成) → 可拔电。
 *
 * 现场使用(配合手机闹钟 10:00 / 16:00 / 22:00 各开机一次):
 *   - BOOT 按键 = 不重新插拔、再补采一组(会话号+1)
 *   - 错误音 = 3声低音(闪存满/写入失败),此时接电脑看串口
 *   - 上电后先等 3 秒判别模式:期间收到串口字节(如 export_s3.py 在轮询)
 *     = 调试/导出模式(两声短高音,不自动采集,直接进串口命令循环);
 *     没收到(充电宝、或仅插电脑) = 照常自动采集,提示音正常
 *   - 设备无 RTC、无天线(WiFi/BLE 不可用),拿不到真实时间:
 *     会话只有递增序号 s0001、s0002…,哪个序号对应哪次闹钟,靠手机备忘录记录
 *
 * 数据组织:每个会话 6 个文件 /s0007_c0.wav … /s0007_c5.wav(48kHz/16bit/300ms)
 *   分析端 QC 会自动剔除每会话第 0 条(启动预热),实际每会话 5 条可用。
 *   单片机只追加写入,不读历史;导出/清空用串口命令(见 export_s3.py):
 *   'I'=查信息  'X'=导出全部  'W'+'!'=清空闪存(3秒内确认)
 *
 * 文件系统用 LittleFS(掉电安全;分区表仍是 spiffs 标签,与 SPIFFS 共用分区)。
 * 模组丝印 N16R8 实测 N8R8,必须按 8MB Flash 编译;CDCOnBoot=cdc 串口才走 USB。
 * PartitionScheme 需选 8M with spiffs 方案(default_8MB,FS 分区 1.5MB),FQBN:
 *   esp32:esp32:esp32s3:FlashSize=8M,PSRAM=opi,CDCOnBoot=cdc,PartitionScheme=default_8MB
 * (若 arduino-cli 报 platform not installed,先 export ARDUINO_DIRECTORIES_DATA="D:\AppData\Arduino15")
 */

#include <ESP_I2S.h>
#include <LittleFS.h>
#include <Preferences.h>
#include <algorithm>
#include "chirp_data.h"

// ---------- 引脚(网表 Netlist_Schematic1_2026-09-21) ----------
#define I2S_WS    4
#define I2S_BCLK  5
#define AMP_DIN   7
#define MIC_SD    46
#define AMP_EN    8
#define BOOT_BTN  0      // 板上 BOOT 键(R1 10K 上拉),按下=补采一组

// ---------- 参数 ----------
#define SAMPLE_RATE       48000
#define BLOCK_SAMPLES     256
#define CAPTURE_FRAMES    ((SAMPLE_RATE / 1000) * 300)  // 14400 = 300ms
#define CAPTURES_PER_BOOT 6
#define START_DELAY_MS    5000   // 提示音后等待佩戴
#define CAPTURE_GAP_MS    1000
#define VOL_Q15           (32768 / 3)                   // 提示音音量 ~33%

static I2SClass i2s;
static Preferences prefs;
static int16_t *capBuf;                               // 一条采音 28.8KB
static uint32_t sessionNo;                            // 会话号,NVS 掉电递增
static int32_t stereo32[CHIRP_NUM_SAMPLES * 2];       // chirp 发送缓冲(19.2KB)

// ---------- 音频基础 ----------
static int readBlock(int32_t *raw, int maxFrames) {
  size_t want = (size_t)maxFrames * 2 * sizeof(int32_t);
  size_t got = i2s.readBytes((char *)raw, want);
  return (int)(got / 8);
}

// 提示音:阻塞发正弦,左右槽同值
static void beep(float freqHz, uint32_t ms) {
  static int32_t buf[480 * 2];
  const uint32_t chunk = 480;                          // 10ms
  float phase = 0.0f;
  const float step = 2.0f * (float)M_PI * freqHz / SAMPLE_RATE;
  uint32_t remain = ms;
  while (remain) {
    uint32_t n = remain < chunk ? remain : chunk;
    for (uint32_t i = 0; i < n; i++) {
      int32_t s = ((int32_t)(sinf(phase) * 32000.0f) * VOL_Q15) >> 15;
      buf[2 * i] = s << 16;
      buf[2 * i + 1] = s << 16;
      phase += step;
      if (phase > 2.0f * (float)M_PI) phase -= 2.0f * (float)M_PI;
    }
    i2s.write(buf, n * 2 * sizeof(int32_t));
    remain -= n;
  }
}

static void promptTone() {  // 3声上行短音:开始
  for (int i = 0; i < 3; i++) { beep(880, 120); delay(180); }
}
static void doneTone() {    // 1声长高音:本组完成
  beep(1320, 700);
}
static void failTone() {    // 3声低长音:出错
  for (int i = 0; i < 3; i++) { beep(220, 400); delay(200); }
}

// ---------- chirp 播放(后台任务,不阻塞录音) ----------
void playChirp() {
  for (int i = 0; i < CHIRP_NUM_SAMPLES; i++) {
    int32_t s = (int32_t)chirp_samples[i] << 16;
    stereo32[2 * i] = s;
    stereo32[2 * i + 1] = s;
  }
  i2s.write((const void *)stereo32, sizeof(stereo32));
}
void chirpTask(void *) {
  playChirp();
  vTaskDelete(NULL);
}

// ---------- 采一条到 RAM ----------
static bool recordCapture() {
  static int32_t raw[BLOCK_SAMPLES * 2];
  uint32_t got = 0;
  xTaskCreatePinnedToCore(chirpTask, "chirp", 4096, NULL, 1, NULL, 0);
  while (got < CAPTURE_FRAMES) {
    int frames = readBlock(raw, BLOCK_SAMPLES);
    if (got + frames > CAPTURE_FRAMES) frames = CAPTURE_FRAMES - got;
    for (int i = 0; i < frames; i++) {
      capBuf[got + i] = (int16_t)(raw[2 * i] >> 16);   // 麦克风数据在 slot0
    }
    got += frames;
  }
  return got == CAPTURE_FRAMES;
}

// ---------- WAV 头(44B,尺寸已知所以无需回头补写) ----------
static void putU32(uint8_t *p, uint32_t v) { memcpy(p, &v, 4); }
static void putU16(uint8_t *p, uint16_t v) { memcpy(p, &v, 2); }

static bool saveWav(uint8_t idx, uint32_t frames) {
  char path[32];
  snprintf(path, sizeof(path), "/s%04u_c%u.wav", (unsigned)sessionNo, (unsigned)idx);
  File f = LittleFS.open(path, FILE_WRITE);
  if (!f) { Serial.printf("ERROR: open %s failed\n", path); return false; }
  uint32_t dataBytes = frames * 2;
  uint8_t h[44];
  memcpy(h, "RIFF", 4);          putU32(h + 4, 36 + dataBytes);
  memcpy(h + 8, "WAVE", 4);      memcpy(h + 12, "fmt ", 4);
  putU32(h + 16, 16);            putU16(h + 20, 1);          // PCM
  putU16(h + 22, 1);             putU32(h + 24, SAMPLE_RATE);
  putU32(h + 28, SAMPLE_RATE * 2); putU16(h + 32, 2); putU16(h + 34, 16);
  memcpy(h + 36, "data", 4);     putU32(h + 40, dataBytes);
  f.write(h, 44);
  f.write((uint8_t *)capBuf, dataBytes);
  f.close();
  Serial.printf("saved %s (%u samples)\n", path, (unsigned)frames);
  return true;
}

// ---------- 一个会话 = 6 条采音 ----------
static void runSession() {
  for (uint8_t i = 0; i < CAPTURES_PER_BOOT; i++) {
    bool ok = recordCapture() && saveWav(i, CAPTURE_FRAMES);
    if (!ok) { failTone(); return; }
    if (i < CAPTURES_PER_BOOT - 1) delay(CAPTURE_GAP_MS);
  }
}

// ---------- 串口:导出/清空(接电脑时用,协议见 export_s3.py) ----------
static uint16_t crc16(const uint8_t *d, size_t len) {
  uint16_t c = 0xFFFF;
  for (size_t i = 0; i < len; i++) {
    c ^= (uint16_t)d[i] << 8;
    for (int b = 0; b < 8; b++) c = (c & 0x8000) ? (c << 1) ^ 0x1021 : (c << 1);
  }
  return c;
}

static void serialWriteDraining(const uint8_t *data, size_t len) {
  size_t off = 0;
  while (off < len) {
    while (Serial.available()) { Serial.read(); }
    off += Serial.write(data + off, len - off);
  }
}

// 数据帧: A5 5A | type=0x01 | u16 nameLen | name | u32 size | payload | u16 crc
// 结束帧: A5 5A | type=0x02 | u16 count | u32 totalBytes | u16 crc
static void exportAll() {
  File root = LittleFS.open("/");
  std::vector<String> names;
  for (File entry = root.openNextFile(); entry; entry = root.openNextFile()) {
    String nm = entry.name();
    if (!entry.isDirectory() && nm.startsWith("s") && nm.endsWith(".wav")) {
      names.push_back(nm);
    }
  }
  root.close();
  std::sort(names.begin(), names.end());
  uint32_t totalBytes = 0;
  for (String &nm : names) {
    File f = LittleFS.open("/" + nm, "r");
    if (!f) continue;
    uint32_t size = f.size();
    uint8_t *payload = (uint8_t *)malloc(size ? size : 1);
    if (!payload) { f.close(); failTone(); return; }
    f.read(payload, size);
    f.close();

    uint16_t crcBufLen = 1 + 2 + nm.length() + 4 + size;
    uint8_t *crcBuf = (uint8_t *)malloc(crcBufLen);
    if (!crcBuf) { free(payload); failTone(); return; }
    size_t o = 0;
    crcBuf[o++] = 0x01;
    putU16(crcBuf + o, nm.length()); o += 2;
    memcpy(crcBuf + o, nm.c_str(), nm.length()); o += nm.length();
    putU32(crcBuf + o, size); o += 4;
    memcpy(crcBuf + o, payload, size); o += size;

    uint8_t hdr[4] = { 0xA5, 0x5A };
    serialWriteDraining(hdr, 2);
    serialWriteDraining(crcBuf, o);
    putU16(hdr, crc16(crcBuf, o));
    serialWriteDraining(hdr, 2);
    totalBytes += size;
    free(payload); free(crcBuf);
    Serial.printf("sent %s (%u B)\n", nm.c_str(), (unsigned)size);
  }
  uint8_t endBuf[11];
  endBuf[0] = 0xA5; endBuf[1] = 0x5A; endBuf[2] = 0x02;
  putU16(endBuf + 3, names.size());
  putU32(endBuf + 5, totalBytes);
  putU16(endBuf + 9, crc16(endBuf + 2, 7));
  serialWriteDraining(endBuf, 11);
  Serial.printf("export done: %u files, %u bytes\n", (unsigned)names.size(), (unsigned)totalBytes);
}

static void showInfo() {
  uint32_t used = LittleFS.usedBytes(), total = LittleFS.totalBytes();
  uint32_t count = 0;
  File root = LittleFS.open("/");
  for (File entry = root.openNextFile(); entry; entry = root.openNextFile())
    if (!entry.isDirectory()) count++;
  root.close();
  Serial.printf("session=%u files=%u used=%uKB total=%uKB free=%uKB\n",
                (unsigned)sessionNo, (unsigned)count,
                (unsigned)(used / 1024), (unsigned)(total / 1024),
                (unsigned)((total - used) / 1024));
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== S3 standalone logger ===");
  Serial.println("commands: I=info  X=export all  W+!=wipe");

  pinMode(AMP_EN, OUTPUT);
  digitalWrite(AMP_EN, HIGH);
  pinMode(BOOT_BTN, INPUT);   // 板上已有 R1 10K 上拉

  i2s.setPins(I2S_BCLK, I2S_WS, AMP_DIN, MIC_SD);
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("ERROR: i2s begin failed");
    while (true) { failTone(); delay(3000); }
  }

  capBuf = (int16_t *)malloc(sizeof(int16_t) * CAPTURE_FRAMES);
  if (!capBuf) { Serial.println("ERROR: alloc failed"); while (true) { failTone(); delay(3000); } }

  prefs.begin("nslog", false);
  // 不允许 begin(true) 无条件格式化——那会清掉历史数据。
  // 用 NVS 标记区分:从未挂载成功过(全新板/新分区)→ 首启格式化一次;
  // 挂载成功过之后又失败 → 板上可能有历史数据,报错停机,交给人工。
  if (!LittleFS.begin(false)) {
    if (prefs.getBool("fsok", false)) {
      Serial.println("ERROR: LittleFS mount failed (device has history, not formatting)");
      while (true) { failTone(); delay(3000); }
    }
    Serial.println("first boot: formatting LittleFS once ...");
    if (!LittleFS.format() || !LittleFS.begin(false)) {
      Serial.println("ERROR: LittleFS format failed");
      while (true) { failTone(); delay(3000); }
    }
    prefs.putBool("fsok", true);
  }

  sessionNo = prefs.getUInt("sess", 0);   // 会话号只在真正开录时才 +1 写回(调试开机不烧号)

  // ICS43434 上电预热
  static int32_t trash[BLOCK_SAMPLES * 2];
  for (int i = 0; i < 8; i++) readBlock(trash, BLOCK_SAMPLES);

  // 闪存余量检查:本组 6 条 + 余量
  if (LittleFS.totalBytes() - LittleFS.usedBytes() <
      (uint32_t)CAPTURES_PER_BOOT * (CAPTURE_FRAMES * 2 + 128) + 64 * 1024) {
    Serial.println("ERROR: flash nearly full, export & wipe first");
    while (true) { failTone(); delay(3000); }
  }

  // 调试/导出模式判定:上电后等 3 秒,收到主机发来的串口字节才算"电脑在用"。
  // 不用 HWCDCSerial.isConnected() 判定——它看的是 USB 主机的 SOF 包,插在电脑上
  // 即使没开串口也为真,用户在电脑上测现场流程时就完全静默。
  // export_s3.py 打开端口后 ~1.3s 内必发 'I',必然落进窗口;
  // 充电宝上电/仅插电脑不开口 → 窗口无字节 → 照常自动采集(提示音正常)。
  uint32_t t0 = millis();
  bool debugMode = false;
  while (millis() - t0 < 3000) {
    if (Serial.available()) { debugMode = true; break; }
    delay(10);
  }
  if (debugMode) {
    Serial.println("debug mode (serial activity): skip auto session");
    beep(1320, 90); delay(110); beep(1320, 90);   // 两声短高音 = 调试模式
  } else {
    sessionNo++;
    prefs.putUInt("sess", sessionNo);
    promptTone();
    delay(START_DELAY_MS);
    runSession();
    doneTone();
  }
  showInfo();
}

void loop() {
  // BOOT 按键 = 补采一组(会话号递增)
  static uint32_t pressMs = 0;
  if (digitalRead(BOOT_BTN) == LOW) {
    if (!pressMs) pressMs = millis();
    else if (millis() - pressMs > 100) {
      pressMs = 0;
      while (digitalRead(BOOT_BTN) == LOW) delay(10);   // 等松开
      sessionNo++;
      prefs.putUInt("sess", sessionNo);
      promptTone();
      delay(START_DELAY_MS);
      runSession();
      doneTone();
      showInfo();
    }
  } else {
    pressMs = 0;
  }

  // 串口命令(接电脑时)
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == 'I' || c == 'i') showInfo();
    else if (c == 'X' || c == 'x') exportAll();
    else if (c == 'W' || c == 'w') {
      Serial.println("send ! within 3s to confirm wipe");
      uint32_t t0 = millis();
      bool go = false;
      while (millis() - t0 < 3000) {
        if (Serial.available() && Serial.read() == '!') { go = true; break; }
        delay(10);
      }
      if (go) {
        LittleFS.format();
        Serial.println("formatted");
        beep(660, 300);
      } else {
        Serial.println("wipe cancelled");
      }
    }
  }
  delay(5);
}
