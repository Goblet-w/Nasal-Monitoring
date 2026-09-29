#!/usr/bin/env python3
"""NoSense module 采集脚本：串口发 'C' 触发 chirp+录音，接收二进制帧落盘 WAV。

协议与 esp32_mic_speaker.ino 对应：
  命令 'C'（单字节）-> 一帧 A5 5A | u32 seq | u32 t_ms | u32 n | int16[n] | u16 crc16
  半双工轮替：发出命令后，收到完整合法帧（CRC 校验通过）之前不发下一条命令。
  设备空闲时会输出 ASCII 状态行，本脚本只在其间发送命令。

数据落在 <repo>/raw_data/nosense/ 下，每次采集一个 WAV + 会话日志 CSV。
PQ module 用 nose/pq_i2c_reader 的脚本分开单独采集，不做同时记录。
"""
from __future__ import annotations

import argparse
import csv
import struct
import time
import wave
from datetime import datetime
from pathlib import Path

import numpy as np

try:
    import serial
    from serial.tools import list_ports
except ImportError:
    print("Missing pyserial. Install: python -m pip install pyserial numpy", file=__import__("sys").stderr)
    raise SystemExit(1)

SAMPLE_RATE = 48000
FRAME_HEADER = b"\xA5\x5A"
META_LEN = 12  # seq(4) + t_ms(4) + n(4)，不含 2 字节帧头


def parse_args() -> argparse.Namespace:
    p = argparse.ArgumentParser(description="Capture chirp recordings from NoSense module.")
    p.add_argument("--port", default="auto", help="NoSense serial port, e.g. COM6. Default: auto.")
    p.add_argument("--baud", type=int, default=921600)
    p.add_argument("--count", type=int, default=10, help="Number of captures. Default: 10.")
    p.add_argument("--interval", type=float, default=1.0, help="Seconds between captures. Default: 1.0.")
    p.add_argument("--out", type=Path,
                   default=Path(__file__).resolve().parents[1] / "raw_data" / "nosense")
    p.add_argument("--session", default=None, help="Session name prefix. Default: timestamp.")
    return p.parse_args()


def choose_serial_port(requested: str, keywords: tuple[str, ...]) -> str:
    if requested.lower() != "auto":
        return requested
    ports = list(list_ports.comports())
    if not ports:
        raise RuntimeError("No serial port was found.")
    matched = [
        port for port in ports
        if any(k in (port.description or "").lower() for k in keywords)
    ]
    if len(matched) == 1:
        return matched[0].device
    if len(ports) == 1:
        return ports[0].device
    choices = ", ".join(f"{p.device} ({p.description})" for p in ports)
    raise RuntimeError(f"Ambiguous ports: {choices}. Use --port COMx.")


def crc16_ccitt(data: bytes, init: int = 0xFFFF) -> int:
    crc = init
    for byte in data:
        crc ^= byte << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc


def read_exact(port: serial.Serial, n: int, timeout_s: float = 5.0) -> bytes:
    deadline = time.monotonic() + timeout_s
    buf = bytearray()
    while len(buf) < n:
        if time.monotonic() > deadline:
            raise TimeoutError(f"Serial read timeout: wanted {n} bytes, got {len(buf)}")
        chunk = port.read(n - len(buf))
        if chunk:
            buf.extend(chunk)
    return bytes(buf)


def read_frame(port: serial.Serial, timeout_s: float = 5.0) -> tuple[int, int, np.ndarray]:
    """扫描帧头，读取并校验一帧，返回 (seq, t_ms, samples)。"""
    deadline = time.monotonic() + timeout_s
    while True:
        if time.monotonic() > deadline:
            raise TimeoutError("No frame header found in time.")
        b = port.read(1)
        if b != FRAME_HEADER[:1]:
            continue
        b2 = port.read(1)
        if b2 != FRAME_HEADER[1:]:
            continue
        meta = read_exact(port, META_LEN, timeout_s)
        seq, t_ms, n = struct.unpack("<III", meta)
        payload = read_exact(port, n * 2, timeout_s)
        crc_bytes = read_exact(port, 2, timeout_s)
        (crc_rx,) = struct.unpack(">H", crc_bytes)
        if crc16_ccitt(FRAME_HEADER + meta + payload) != crc_rx:
            print(f"WARN: CRC mismatch on seq={seq}, skipping")
            deadline = time.monotonic() + timeout_s
            continue
        samples = np.frombuffer(payload, dtype="<i2").astype(np.int16)
        return seq, t_ms, samples


def main() -> int:
    import sys

    args = parse_args()
    session = args.session or datetime.now().strftime("nosense_%Y%m%d_%H%M%S")
    # 每次会话单独一个文件夹，避免 WAV 堆在一起
    out_dir = args.out / session
    out_dir.mkdir(parents=True, exist_ok=True)

    try:
        ns_port = choose_serial_port(
            args.port, ("ch343", "ch340", "cp210", "ftdi", "usb serial", "uart")
        )
    except RuntimeError as e:
        print(f"Cannot pick port: {e}", file=sys.stderr)
        return 1

    log_csv = out_dir / f"{session}_log.csv"

    with log_csv.open("w", newline="", encoding="utf-8") as log_f:
        log_w = csv.writer(log_f)
        log_w.writerow(("index", "sent_at", "device_ms", "n_samples", "peak", "rms", "wav"))

        with serial.Serial(ns_port, args.baud, timeout=0.5) as ns:
            print(f"NoSense on {ns_port} @ {args.baud}")
            time.sleep(0.5)
            ns.reset_input_buffer()

            for i in range(args.count):
                # 排空状态行，再发命令；收到完整帧前不发下一条（半双工轮替）
                ns.reset_input_buffer()
                sent_at = datetime.now().isoformat(timespec="milliseconds")
                ns.write(b"C")
                try:
                    seq, t_ms, samples = read_frame(ns, timeout_s=5.0)
                except TimeoutError as e:
                    print(f"[{i + 1}/{args.count}] FAILED: {e}")
                    continue

                wav_name = f"{session}_{i:03d}.wav"
                wav_path = out_dir / wav_name
                with wave.open(str(wav_path), "wb") as wf:
                    wf.setnchannels(1)
                    wf.setsampwidth(2)
                    wf.setframerate(SAMPLE_RATE)
                    wf.writeframes(samples.tobytes())

                peak = int(np.max(np.abs(samples)))
                rms = float(np.sqrt(np.mean(samples.astype(np.float64) ** 2)))
                log_w.writerow((i, sent_at, t_ms, len(samples), peak, f"{rms:.1f}", wav_name))
                log_f.flush()
                print(f"[{i + 1}/{args.count}] seq={seq} device_ms={t_ms} "
                      f"n={len(samples)} peak={peak} rms={rms:.1f} -> {wav_name}")

                time.sleep(args.interval)

    print(f"Done. Log: {log_csv}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
