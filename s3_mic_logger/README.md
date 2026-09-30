# s3_mic_logger — S3 单板随身采集(无 PC 独立运行)

和 `../s3_mic_speaker/`(V0,接电脑采集)共用同一块板子、同一套 chirp,区别是:
**上电即自动采集,数据存板载 Flash,事后接电脑导出**。两套固件并存,烧哪个取决于场景。

## 现场流程(配合手机闹钟 10:00 / 16:00 / 22:00)

```
闹钟响 → 充电宝上电 → (约4秒)嘟嘟嘟3声(开始) → 停5秒(戴好) 
       → 嘀+扫频声×6条(自动,约8秒) → 长响一声(完成) → 拔电收工
```

- 提示音含义:**3声上行**=开始采集,**1声长高音**=完成,**3声低音**=出错(此时接电脑看串口),
  **2声短高音**=调试模式(连着电脑导出,不采集)
- **BOOT 按键** = 不重新插拔、再补采一组(会话号+1,同样3声提示)
- **模式判定**:上电后固件先等 3 秒,期间收到串口字节(如 `export_s3.py` 打开口后会
  轮询发 `I`)才进调试/导出模式——不自动采集、不烧会话号,直接进串口命令循环。
  没收到字节(充电宝上电、插电脑充电、开裸串口监视器不敲键)则照常自动采集。
  必须等这 3 秒:Windows 打开 USB-Serial-JTAG 口会触发芯片复位,不判别的话每次
  连电脑都会混入一组桌面噪声
- 会话号只在真正开录时递增(复位、调试开机不烧号)
- **首次上电**(新板/刚换分区方案)会自动格式化一次 LittleFS 再采集;之后挂载失败
  视为有历史数据,报错停机不格式化,防止误删
- 每个会话 6 条 WAV(48kHz/16bit/300ms),存为 `/s0007_c0.wav` … `s0007_c5.wav`
- **没有真实时间**:板上无 RTC 后备、模组无天线(WiFi/BLE 不可用),会话只有递增序号。
  哪个序号对应 10/16/22 哪次、左鼻孔还是右鼻孔,用手机备忘录记,如:`s0001-s0002: 10点左`
- 注意 USB-C 只有 CC1 有 Rd,**反插不通电**,先用充电宝试好方向再随身带

## 导出到电脑

```
cd s3_mic_logger
python export_s3.py                # 自动找口 → raw_data/s3/import_<时间戳>/
python export_s3.py --wipe        # 导出成功后清空板载闪存(会再要一次确认)
```

导出结构(直接兼容 `../analysis/analyze_session.py`):
```
raw_data/s3/import_20261001_1005/s0007/s0007_000.wav ... s0007_005.wav
```
每个 `sXXXX` 子文件夹 = 一次开机 = 一个会话,分析器会自动剔除每会话第 0 条(预热)。

容量:default_8MB 分区下 LittleFS 分区 1.5MB ≈ 54 条 ≈ 9 个会话 ≈ **3 天**(3 会话/天)。
**建议每 2~3 天导出+`--wipe` 一次**;写损 ~0.5MB/天,LittleFS 磨损均衡下可忽略。

## 编译烧录

模组丝印 N16R8 实测 N8R8,必须 8MB Flash;PartitionScheme 选 `default_8MB`
(菜单名 "8M with spiffs (3MB APP/1.5MB SPIFFS)",`default_8m` 不是合法值):

```
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=opi,CDCOnBoot=cdc,PartitionScheme=default_8MB s3_mic_logger
arduino-cli upload -p COM11 --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=opi,CDCOnBoot=cdc,PartitionScheme=default_8MB s3_mic_logger
```

- 若报 `platform not installed`:先 `export ARDUINO_DIRECTORIES_DATA="D:\AppData\Arduino15"`
- **换分区方案会清空数据分区**,导出完再换;第一块板首次烧录无影响
- 本地 esp32 core 是 3.3.11:目录遍历用 `File::openNextFile()`(不是 2.x 的 `Dir/openDir`)
- 串口 115200,仅接电脑调试用,现场不需要

## 串口命令(接电脑时)

| 命令 | 作用 |
|---|---|
| `I` | 会话号、文件数、闪存用量 |
| `X` | 导出全部 WAV(带 CRC 帧协议,配 export_s3.py) |
| `W` + `!` | 3 秒内发 `!` 确认,格式化数据分区(会话号计数器在 NVS,不受影响) |

## 与 V0(s3_mic_speaker)的差异

| | s3_mic_speaker(V0) | s3_mic_logger(本固件) |
|---|---|---|
| 触发 | PC 串口发 `C` | 上电自动 / BOOT 键 |
| 数据去向 | 串口帧回传 PC | 板载 LittleFS,WAV 落盘 |
| 会话标识 | PC 端文件夹名(含时间) | 板上递增序号,无时间 |
| 用途 | 桌面调试、逐条 QC | 随身、闹钟定时采集 |
