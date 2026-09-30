#!/usr/bin/env python3
"""S3 随身采集数据导出脚本:串口 'X' 命令把板载 Flash 里的 WAV 拉到电脑。

对应固件 s3_mic_logger/s3_mic_logger.ino。
传输帧(小端):A5 5A | type=0x01 | u16 nameLen | name | u32 size | payload | u16 crc16
结束帧:       A5 5A | type=0x02 | u16 count | u32 totalBytes | u16 crc16
CRC16-CCITT(init 0xFFFF),对帧头之后全部字节计算,大端存放。

导出目录结构(与 analyze_session.py 的会话约定对齐):
  <out>/s0007/s0007_000.wav ... s0007_005.wav   (一个子文件夹 = 一次开机采集)
之后可直接: python analysis/analyze_session.py <out>/s0007 ...

用法:
  python export_s3.py                       # 自动找口,导到 raw_data/s3/import_<时间戳>/
  python export_s3.py --port COM11 --out D:/tmp/dump
  python export_s3.py --wipe                # 导出成功后清空板载闪存(会再次要求确认)
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
import time
from datetime import datetime
from pathlib import Path

try:
    import serial
    from serial.tools import list_ports
except ImportError:
    print("Missing pyserial. Install: python -m pip install pyserial", file=sys.stderr)
    raise SystemExit(1)

HDR = b"\xA5\x5A"
TYPE_DATA = 0x01
TYPE_END = 0x02
S3_NATIVE_VID_PID = (0x303A, 0x1001)
NAME_RE = re.compile(r"^s(\d+)_c(\d+)\.wav$")   # 板上 File::name() 无前导斜杠


def parse_args() -> argparse.Namespace:
    p = argparse.ArgumentParser(description="Export logger WAVs from the S3 board flash.")
    p.add_argument("--port", default="auto", help="Serial port, e.g. COM11. Default: auto.")
    p.add_argument("--baud", type=int, default=115200)
    p.add_argument("--out", type=Path, default=None,
                   help="Output dir. Default: raw_data/s3/import_<timestamp>/")
    p.add_argument("--wipe", action="store_true",
                   help="After a successful export, wipe the board flash (asks for confirmation).")
    return p.parse_args()


def choose_port(requested: str) -> str:
    if requested.lower() != "auto":
        return requested
    ports = list(list_ports.comports())
    if not ports:
        raise RuntimeError("No serial port found.")
    matched = [p for p in ports if (p.vid, p.pid) == S3_NATIVE_VID_PID]
    if len(matched) == 1:
        return matched[0].device
    if len(ports) == 1:
        return ports[0].device
    choices = ", ".join(f"{p.device} ({p.description})" for p in ports)
    raise RuntimeError(f"Ambiguous ports: {choices}. Use --port COMx.")


def crc16_ccitt(data: bytes, init: int = 0xFFFF) -> int:
    crc = init
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc


def read_exact(ser: serial.Serial, n: int, timeout_s: float = 20.0) -> bytes:
    deadline = time.monotonic() + timeout_s
    buf = bytearray()
    while len(buf) < n:
        if time.monotonic() > deadline:
            raise TimeoutError(f"serial timeout: want {n} bytes, got {len(buf)}")
        chunk = ser.read(n - len(buf))
        if chunk:
            buf.extend(chunk)
    return bytes(buf)


def read_frame(ser: serial.Serial) -> tuple[int, bytes]:
    """读一帧,校验 CRC,返回 (type, body)。同步用滑动窗口:USB 流常有微停顿,
    逐字节扫 A5→5A 会在停顿跨越帧头时吃掉半个同步,之后锁进 payload 里的假帧头。"""
    sync_deadline = time.monotonic() + 30.0
    hist = bytearray(2)
    while True:
        if time.monotonic() > sync_deadline:
            raise TimeoutError("no A5 5A frame header within 30s")
        c = ser.read(1)
        if not c:
            continue
        hist = hist[1:] + c
        if bytes(hist) != HDR:
            continue
        body = read_exact(ser, 1)
        t = body[0]
        if t == TYPE_DATA:
            body += read_exact(ser, 2)
            (name_len,) = struct.unpack("<H", body[-2:])
            hdr = read_exact(ser, name_len + 4)
            (size,) = struct.unpack("<I", hdr[-4:])
            body += hdr + read_exact(ser, size)   # body=[type|len|name|size|payload],与固件 CRC 范围一致
        elif t == TYPE_END:
            body += read_exact(ser, 6)            # count(2)+total(4),body 共 7B 与固件一致
        else:
            hist = bytearray(2)                   # 假同步,继续扫
            continue
        (crc_rx,) = struct.unpack("<H", read_exact(ser, 2))   # 固件 putU16 小端
        if crc16_ccitt(body) != crc_rx:
            raise ValueError(f"CRC mismatch on type={t} frame")
        return t, body


def main() -> int:
    args = parse_args()
    try:
        port = choose_port(args.port)
    except RuntimeError as e:
        print(f"Cannot pick port: {e}", file=sys.stderr)
        return 1
    out_dir = args.out or (Path(__file__).resolve().parents[1] / "raw_data" / "s3"
                           / f"import_{datetime.now().strftime('%Y%m%d_%H%M%S')}")
    out_dir.mkdir(parents=True, exist_ok=True)

    with serial.Serial(port, args.baud, timeout=0.5) as ser:
        print(f"S3 logger on {port} @ {args.baud}")
        ser.dtr = False
        ser.rts = False
        # Windows 下打开 USB-Serial-JTAG 口可能触发芯片复位;固件的 PC 模式
        # (检测到 USB 主机)会在 ~2s 内跳过自动采集进入命令循环。轮询 I 直到应答。
        banner = ""
        deadline = time.monotonic() + 25
        while "session=" not in banner and time.monotonic() < deadline:
            ser.reset_input_buffer()
            ser.write(b"I")
            time.sleep(0.6)
            banner = ser.read(512).decode("utf-8", "replace").strip()
        if "session=" not in banner:
            print("No response to 'I' — check port and cable orientation.", file=sys.stderr)
            return 1
        print(f"device: {banner.splitlines()[-1]}")

        ser.write(b"X")
        files: list[tuple[str, bytes]] = []
        try:
            while True:
                t, body = read_frame(ser)
                if t == TYPE_END:
                    count, total = struct.unpack("<HI", body[1:7])
                    break
                (name_len,) = struct.unpack("<H", body[1:3])
                name = body[3:3 + name_len].decode("ascii")
                (size,) = struct.unpack("<I", body[3 + name_len:7 + name_len])
                payload = body[7 + name_len:7 + name_len + size]
                files.append((name, payload))
                print(f"  {name}  {size} B")
        except (TimeoutError, ValueError) as e:
            print(f"EXPORT FAILED: {e}", file=sys.stderr)
            print("partial files kept on disk; re-run to retry", file=sys.stderr)
            return 1

        if len(files) != count:
            print(f"WARN: device says {count} files, received {len(files)}", file=sys.stderr)

    for name, payload in files:
        m = NAME_RE.match(name)
        if m:
            sess, cap = m.groups()
            sub = out_dir / f"s{int(sess):04d}"
            sub.mkdir(parents=True, exist_ok=True)
            dest = sub / f"s{int(sess):04d}_{int(cap):03d}.wav"
        else:
            dest = out_dir / Path(name).name
        dest.write_bytes(payload)

    sessions = sorted({p.parent.name for p in out_dir.rglob("*.wav")})
    print(f"Done. {len(files)} files, {sum(len(b) for _, b in files)} bytes -> {out_dir}")
    print(f"Sessions: {', '.join(sessions)}")

    if args.wipe and files:
        ans = input("Wipe board flash now? Type YES to confirm: ").strip()
        if ans == "YES":
            with serial.Serial(port, args.baud, timeout=2) as ser:
                ser.reset_input_buffer()
                ser.write(b"W")
                time.sleep(0.3)
                ser.write(b"!")
                time.sleep(2.0)
                resp = ser.read(256).decode("utf-8", "replace")
                print(resp.strip())
                if "formatted" in resp:
                    print("Board flash wiped. Sessions will restart from the next number.")
                else:
                    print("Wipe NOT confirmed by device — check serial output.")
        else:
            print("Skipped wipe.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
