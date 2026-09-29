# s3_mic_speaker — S3 单板声学采集(V0)

ESP32-S3 单板(模组丝印 N16R8、实测 N8R8)上的鼻腔声学采集代码:板载 ICS-43434
麦克风 + MAX98357A 功放共享一条 I2S 总线,发 chirp、收回波。硬件网表见仓库根目录
`Netlist_Schematic1_2026-09-21.net`。

## 文件

- `s3_mic_speaker.ino` — 固件。命令:`C`=播放 chirp(50ms,200→12000Hz)+录 300ms+回传一帧;`H`=只播 chirp;`S`=连续采样流开关(10ms 一包);空闲时每秒打印峰值行。
- `capture_s3.py` — PC 端采集脚本,串口发 `C`、校验 CRC、落盘 WAV + 会话日志 CSV。
- `chirp_data.h` — chirp 波形(与 `esp32_mic_speaker/chirp_data.h` 同源)。

## 编译烧录

模组必须按 8MB Flash 编译(N16R8 丝印实为 N8R8),且 `CDCOnBoot=cdc` 让串口走
板载 USB-Serial-JTAG(缺了它 USB 口全静默):

```
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=opi,CDCOnBoot=cdc s3_mic_speaker
arduino-cli upload -p COM11 --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=opi,CDCOnBoot=cdc s3_mic_speaker
```

若 arduino-cli 报 `platform not installed`,先 `export ARDUINO_DIRECTORIES_DATA="D:\AppData\Arduino15"`。

## 采集

```
cd s3_mic_speaker
python capture_s3.py --session chao_left_normal_20260929_1200 --count 11 --interval 1.0
```

- 端口 auto 按 VID 303A:1001 匹配,也可 `--port COM11`。
- 数据落 `../raw_data/s3/<会话>/`:每条一个 WAV(48kHz/16bit/300ms)+ `<会话>_log.csv`。
- 采集协议与旧双板(`esp32_mic_speaker/`)完全一致:发 `C` 后收到完整 CRC 合法帧前不发下一条;每组 `--count 11`,首条作废(启动预热)。
- 会话命名:`chao_<left|right>_<状态>_YYYYMMDD_HHMM`;left=麦克风侧是左鼻孔。不维护 sessions.csv。

## V0 验证记录(2026-09-29,重装后整机)

- 固件启动、`C/H/S` 命令、流 316 包零坏包、seq 连续。
- chirp 采集 5 条:全帧 14400 样本零 CRC 误包;互相关直达波 7.9–10.3ms,检测强度 557–606σ;峰值 ~6500(-14 dBFS)。
- 互相关系数 ≈ -0.49:功放输出相对模板反相,分析逐条对齐即可。
- 已知限制:麦克风底进声,板平放桌面会被闷;USB-C 仅 CC1 有 Rd,反插可能不通电。
