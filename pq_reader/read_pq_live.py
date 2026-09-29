#!/usr/bin/env python3
from __future__ import annotations

import argparse
import csv
import queue
import sys
import threading
import time
from collections import deque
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

import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation


SERIAL_COLUMNS = (
    "P_raw",
    "Q_raw",
    "P_voltage_V",
    "Q_voltage_V",
    "P",
    "Q",
)
CSV_COLUMNS = ("received_at", "elapsed_s", *SERIAL_COLUMNS)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Record ESP32 P/Q data and show a scrolling live plot."
    )
    parser.add_argument(
        "--port",
        default="auto",
        help="Serial port such as COM10. Default: automatically select it.",
    )
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument(
        "--window",
        type=float,
        default=30.0,
        help="Visible time window in seconds. Default: 30.",
    )
    parser.add_argument(
        "--idle-timeout",
        type=float,
        default=5.0,
        help="Stop after this many seconds without serial data. Default: 5.",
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


def serial_reader(
    port: str,
    baud: int,
    idle_timeout: float,
    messages: queue.Queue[tuple[str, object]],
    stop_event: threading.Event,
) -> None:
    serial_port = None
    try:
        serial_port = serial.Serial(port, baud, timeout=0.5)
        messages.put(("status", f"Connected to {port} at {baud} baud"))
        last_received = time.monotonic()

        while not stop_event.is_set():
            raw_line = serial_port.readline()
            now = time.monotonic()
            if not raw_line:
                if now - last_received >= idle_timeout:
                    messages.put(
                        ("disconnected", f"No serial data for {idle_timeout:g} s")
                    )
                    return
                continue

            last_received = now
            line = raw_line.decode("utf-8", errors="replace").strip()
            if not line:
                continue

            parsed = parse_data_line(line)
            if parsed is None:
                messages.put(("status", line))
            else:
                messages.put(
                    (
                        "data",
                        {
                            "monotonic": now,
                            "received_at": datetime.now().isoformat(
                                timespec="milliseconds"
                            ),
                            **parsed,
                        },
                    )
                )
    except (serial.SerialException, OSError) as error:
        messages.put(("disconnected", f"Serial disconnected: {error}"))
    finally:
        if serial_port is not None and serial_port.is_open:
            serial_port.close()


def padded_limits(values: deque[float]) -> tuple[float, float]:
    low = min(values)
    high = max(values)
    span = high - low
    if span == 0:
        padding = max(abs(low) * 0.05, 0.01)
    else:
        padding = span * 0.12
    return low - padding, high + padding


def run(args: argparse.Namespace) -> tuple[Path, Path, int, str]:
    if args.window <= 0:
        raise ValueError("--window must be greater than zero")
    if args.idle_timeout <= 0:
        raise ValueError("--idle-timeout must be greater than zero")

    port = choose_serial_port(args.port)
    args.output_dir.mkdir(parents=True, exist_ok=True)
    session_name = datetime.now().strftime("pq_live_%Y%m%d_%H%M%S_%f")
    partial_csv = args.output_dir / f"{session_name}.partial.csv"
    csv_path = args.output_dir / f"{session_name}.csv"
    plot_path = args.output_dir / f"{session_name}.png"

    messages: queue.Queue[tuple[str, object]] = queue.Queue()
    stop_event = threading.Event()
    reader = threading.Thread(
        target=serial_reader,
        args=(port, args.baud, args.idle_timeout, messages, stop_event),
        daemon=True,
    )

    times: deque[float] = deque()
    pressures: deque[float] = deque()
    flows: deque[float] = deque()
    first_sample_time: float | None = None
    sample_count = 0
    stop_reason = "plot window closed"
    disconnected = False
    last_flush = time.monotonic()

    figure, (pressure_axis, flow_axis) = plt.subplots(
        2, 1, figsize=(11, 7), sharex=True
    )
    figure.canvas.manager.set_window_title("ESP32-S3 P/Q live recording")
    figure.suptitle(f"Live P/Q | waiting for {port}")

    pressure_line, = pressure_axis.plot([], [], color="#2563eb", linewidth=1.6)
    flow_line, = flow_axis.plot([], [], color="#16a34a", linewidth=1.6)
    pressure_axis.set_ylabel("P")
    pressure_axis.set_title("Pressure")
    flow_axis.set_ylabel("Q")
    flow_axis.set_xlabel("Time relative to latest sample (s)")
    flow_axis.set_title("Flow")
    pressure_axis.grid(True, alpha=0.25)
    flow_axis.grid(True, alpha=0.25)
    pressure_axis.set_xlim(-args.window, 0)

    def on_close(_event: object) -> None:
        stop_event.set()

    figure.canvas.mpl_connect("close_event", on_close)

    with partial_csv.open("w", newline="", encoding="utf-8") as csv_file:
        writer = csv.DictWriter(csv_file, fieldnames=CSV_COLUMNS)
        writer.writeheader()
        csv_file.flush()
        reader.start()

        def update(_frame: int) -> tuple[object, object]:
            nonlocal first_sample_time
            nonlocal sample_count
            nonlocal stop_reason
            nonlocal disconnected
            nonlocal last_flush

            while True:
                try:
                    message_type, payload = messages.get_nowait()
                except queue.Empty:
                    break

                if message_type == "status":
                    figure.suptitle(f"Live P/Q | {payload}")
                    continue

                if message_type == "disconnected":
                    stop_reason = str(payload)
                    disconnected = True
                    stop_event.set()
                    figure.suptitle(f"Live P/Q | {stop_reason}")
                    continue

                if message_type != "data":
                    continue

                row_data = payload
                assert isinstance(row_data, dict)
                sample_time = float(row_data.pop("monotonic"))
                if first_sample_time is None:
                    first_sample_time = sample_time
                elapsed = sample_time - first_sample_time

                row = {
                    "received_at": row_data["received_at"],
                    "elapsed_s": round(elapsed, 6),
                    **{column: row_data[column] for column in SERIAL_COLUMNS},
                }
                writer.writerow(row)
                sample_count += 1

                times.append(elapsed)
                pressures.append(float(row_data["P"]))
                flows.append(float(row_data["Q"]))

            if time.monotonic() - last_flush >= 1.0:
                csv_file.flush()
                last_flush = time.monotonic()

            if times:
                latest = times[-1]
                cutoff = latest - args.window
                while len(times) > 1 and times[0] < cutoff:
                    times.popleft()
                    pressures.popleft()
                    flows.popleft()

                relative_times = [sample_time - latest for sample_time in times]
                pressure_line.set_data(relative_times, pressures)
                flow_line.set_data(relative_times, flows)
                pressure_axis.set_xlim(-args.window, 0)
                pressure_axis.set_ylim(*padded_limits(pressures))
                flow_axis.set_ylim(*padded_limits(flows))

            if disconnected:
                figure.canvas.draw_idle()
                figure.savefig(plot_path, dpi=160, bbox_inches="tight")
                plt.close(figure)

            return pressure_line, flow_line

        animation = FuncAnimation(
            figure,
            update,
            interval=100,
            blit=False,
            cache_frame_data=False,
        )

        try:
            plt.tight_layout(rect=(0, 0, 1, 0.95))
            plt.show()
        except KeyboardInterrupt:
            stop_reason = "stopped by user"
            stop_event.set()
        finally:
            # Keep a live reference until the GUI loop has finished.
            _ = animation
            stop_event.set()
            reader.join(timeout=2.0)
            csv_file.flush()

    if not plot_path.exists():
        figure.savefig(plot_path, dpi=160, bbox_inches="tight")
    partial_csv.replace(csv_path)
    return csv_path, plot_path, sample_count, stop_reason


def main() -> int:
    args = parse_args()
    try:
        csv_path, plot_path, sample_count, stop_reason = run(args)
    except (RuntimeError, ValueError, serial.SerialException, OSError) as error:
        print(f"Cannot start live recording: {error}", file=sys.stderr)
        return 1

    print(f"Stopped: {stop_reason}")
    print(f"Saved {sample_count} samples to: {csv_path}")
    print(f"Saved final plot to: {plot_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
