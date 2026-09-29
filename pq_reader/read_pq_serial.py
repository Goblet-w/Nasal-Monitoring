#!/usr/bin/env python3
from __future__ import annotations

import argparse
import csv
import sys
import time
from datetime import datetime
from pathlib import Path

try:
    import serial
    from serial.tools import list_ports
except ImportError:
    print(
        "Missing pyserial. Install it with: "
        "python -m pip install -r requirements.txt",
        file=sys.stderr,
    )
    raise SystemExit(1)

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt


SERIAL_COLUMNS = (
    "P_raw",
    "Q_raw",
    "P_voltage_V",
    "Q_voltage_V",
    "P",
    "Q",
)
CSV_COLUMNS = ("received_at", "elapsed_s", *SERIAL_COLUMNS)
PLOT_COLUMNS = (
    ("P_voltage_V", "Pressure input voltage", "V", "#2563eb"),
    ("Q_voltage_V", "Flow input voltage", "V", "#16a34a"),
    ("P", "Calibrated pressure", "P unit", "#dc2626"),
    ("Q", "Calibrated flow", "Q unit", "#7c3aed"),
)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Record ESP32 ADS1115 P/Q serial data and plot it on disconnect."
    )
    parser.add_argument(
        "--port",
        default="auto",
        help="Serial port such as COM5. Default: automatically select it.",
    )
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument(
        "--idle-timeout",
        type=float,
        default=5.0,
        help="Save and stop after this many seconds without serial data.",
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=Path(__file__).resolve().parent / "recordings",
    )
    return parser.parse_args()


def choose_serial_port(requested: str) -> str:
    if requested.lower() != "auto":
        return requested

    ports = list(list_ports.comports())
    if not ports:
        raise RuntimeError("No serial port was found.")
    if len(ports) == 1:
        return ports[0].device

    uart_bridge_keywords = (
        "ch343",
        "ch340",
        "cp210",
        "ftdi",
        "usb-to-uart",
        "usb enhanced serial",
        "usb-enhanced-serial",
    )
    uart_bridges = [
        port
        for port in ports
        if any(
            word in (port.description or "").lower()
            for word in uart_bridge_keywords
        )
    ]
    if len(uart_bridges) == 1:
        return uart_bridges[0].device

    preferred_keywords = ("esp32", "usb serial", "usb jtag", "uart")
    preferred = [
        port
        for port in ports
        if any(
            word in (port.description or "").lower()
            for word in preferred_keywords
        )
    ]
    if len(preferred) == 1:
        return preferred[0].device

    choices = ", ".join(
        f"{port.device} ({port.description})" for port in ports
    )
    raise RuntimeError(
        f"Multiple serial ports were found: {choices}. "
        "Run again with --port COMx."
    )


def parse_data_line(line: str) -> dict[str, float] | None:
    parts = [part.strip() for part in line.split(",")]
    if len(parts) != len(SERIAL_COLUMNS):
        return None

    try:
        values = [float(part) for part in parts]
    except ValueError:
        return None

    return dict(zip(SERIAL_COLUMNS, values))


def save_plot(rows: list[dict[str, float | str]], output_path: Path) -> None:
    figure, axes = plt.subplots(2, 2, figsize=(12, 7), sharex=True)
    figure.suptitle("ESP32 ADS1115 P/Q recording")

    if rows:
        times = [float(row["elapsed_s"]) for row in rows]
        for axis, (column, title, unit, color) in zip(axes.flat, PLOT_COLUMNS):
            values = [float(row[column]) for row in rows]
            axis.plot(times, values, color=color, linewidth=1.5)
            axis.set_title(title)
            axis.set_ylabel(unit)
            axis.grid(True, alpha=0.25)
        axes[1, 0].set_xlabel("Time (s)")
        axes[1, 1].set_xlabel("Time (s)")
    else:
        for axis in axes.flat:
            axis.axis("off")
        figure.text(0.5, 0.5, "No valid P/Q samples were received.", ha="center")

    figure.tight_layout(rect=(0, 0, 1, 0.95))
    figure.savefig(output_path, dpi=160, bbox_inches="tight")
    plt.close(figure)


def record(args: argparse.Namespace) -> tuple[Path, Path, int, str]:
    port = choose_serial_port(args.port)
    args.output_dir.mkdir(parents=True, exist_ok=True)

    session_name = datetime.now().strftime("pq_%Y%m%d_%H%M%S")
    partial_csv_path = args.output_dir / f"{session_name}.partial.csv"
    csv_path = args.output_dir / f"{session_name}.csv"
    plot_path = args.output_dir / f"{session_name}.png"

    rows: list[dict[str, float | str]] = []
    started_monotonic = time.monotonic()
    last_received_monotonic = started_monotonic
    stop_reason = "serial closed"

    print(f"Opening {port} at {args.baud} baud...")
    with partial_csv_path.open("w", newline="", encoding="utf-8") as csv_file:
        writer = csv.DictWriter(csv_file, fieldnames=CSV_COLUMNS)
        writer.writeheader()
        csv_file.flush()

        serial_port = None
        try:
            serial_port = serial.Serial(port, args.baud, timeout=1.0)
            print("Recording. Unplug the serial cable or press Ctrl+C to save.")

            while True:
                raw_line = serial_port.readline()
                now_monotonic = time.monotonic()

                if not raw_line:
                    if now_monotonic - last_received_monotonic >= args.idle_timeout:
                        stop_reason = f"no serial data for {args.idle_timeout:g} seconds"
                        break
                    continue

                last_received_monotonic = now_monotonic
                line = raw_line.decode("utf-8", errors="replace").strip()
                if not line:
                    continue

                parsed = parse_data_line(line)
                if parsed is None:
                    print(f"Device: {line}")
                    continue

                row: dict[str, float | str] = {
                    "received_at": datetime.now().isoformat(timespec="milliseconds"),
                    "elapsed_s": round(now_monotonic - started_monotonic, 3),
                    **parsed,
                }
                rows.append(row)
                writer.writerow(row)
                csv_file.flush()

                print(
                    f"t={row['elapsed_s']:>7.3f}s  "
                    f"P={parsed['P']:.6f}  Q={parsed['Q']:.6f}"
                )
        except KeyboardInterrupt:
            stop_reason = "stopped by user"
        except (serial.SerialException, OSError) as error:
            stop_reason = f"serial disconnected: {error}"
        finally:
            if serial_port is not None and serial_port.is_open:
                serial_port.close()

    partial_csv_path.replace(csv_path)
    save_plot(rows, plot_path)
    return csv_path, plot_path, len(rows), stop_reason


def main() -> int:
    args = parse_args()
    try:
        csv_path, plot_path, sample_count, stop_reason = record(args)
    except (RuntimeError, serial.SerialException, OSError) as error:
        print(f"Cannot start recording: {error}", file=sys.stderr)
        return 1

    print(f"Stopped: {stop_reason}")
    print(f"Saved {sample_count} samples to: {csv_path}")
    print(f"Saved plot to: {plot_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
