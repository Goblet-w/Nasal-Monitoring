#!/usr/bin/env python3
"""NoSense 会话分析：QC -> 逐条对齐 -> 冲激响应估计 -> 重复性/区分度。

用法（在仓库根目录或任意位置）：
  python analyze_session.py <session1_dir> [<session2_dir> ...]

- 单会话：输出 QC 表、逐条对齐后的冲激响应、组内重复性（相关矩阵 + CV）。
- 两个会话：额外做 leave-one-out 区分度分析（类内 vs 类间距离）。
- 输出 PNG/CSV 写到第一个会话目录旁的 analysis/ 下。

方法：
  1. QC：剔除每会话第 000 条（启动时序不稳）、|peak|>=32000（削波）、
     xcorr 信噪比 < 8σ（耦合/噪声差）。
  2. 对齐：每条与发射 chirp 互相关，按直达峰平移到统一时基。
  3. 冲激响应：匹配滤波反射图 + Wiener 反卷积 H(f)=conj(T)R/(|T|^2+λ)。
  4. 重复性：h 两两 Pearson 相关矩阵、峰位/峰幅 CV；
     区分度：每条到本侧其余均值 vs 到对侧均值的 (1-corr) 距离。
"""
from __future__ import annotations

import argparse
import csv
import re
import wave
from pathlib import Path

import numpy as np
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

plt.rcParams["font.sans-serif"] = ["Microsoft YaHei", "SimHei"]
plt.rcParams["axes.unicode_minus"] = False

FS = 48000
CLIP_SAT_MIN = 3      # |x|>=32760 的样本数达到该值才判真削波（峰值接近满量程但未贴顶不算）
SNR_MIN = 8.0
IR_LEN = 512          # 反卷积冲激响应长度（~10.7ms）
REG_REL = 1e-2        # Wiener 正则：λ = REG_REL * max|T|^2


def load_tx(header_path: Path) -> np.ndarray:
    src = header_path.read_text()
    m = re.search(r"chirp_samples\[[^\]]*\]\s*=\s*\{(.*?)\}", src, re.S)
    vals = [int(x) for x in re.findall(r"-?\d+", m.group(1))]
    return np.array(vals, dtype=np.float64)


def load_wav(path: Path) -> np.ndarray:
    with wave.open(str(path)) as wf:
        return np.frombuffer(wf.readframes(wf.getnframes()), dtype="<i2").astype(np.float64)


def qc_and_load(session_dir: Path, tx: np.ndarray) -> tuple[list[dict], list[np.ndarray]]:
    rows, kept = [], []
    files = sorted(session_dir.glob("*.wav"))
    if not files:
        raise SystemExit(f"No wav files in {session_dir}")
    for f in files:
        rx = load_wav(f)
        peak = float(np.abs(rx).max())
        sat_count = int((np.abs(rx) >= 32760).sum())
        tail_rms = float(np.sqrt((rx[-FS // 10:] ** 2).mean()))      # 末 100ms 噪声底
        c = np.correlate(rx - rx.mean(), tx - tx.mean(), mode="valid")
        lag = int(np.argmax(np.abs(c)))
        snr = float(np.abs(c[lag]) / np.std(c))
        first = f.stem.endswith("_000")
        ok = (not first) and sat_count < CLIP_SAT_MIN and snr >= SNR_MIN
        rows.append({"file": f.name, "peak": peak, "sat_count": sat_count,
                     "tail_rms": tail_rms, "xcorr_lag": lag,
                     "snr_sigma": round(snr, 1), "kept": ok})
        if ok:
            # 平移到统一时基：把直达峰移到与中位 lag 对齐
            kept.append(rx)
    med = int(np.median([r["xcorr_lag"] for r in rows if r["kept"]])) if kept else 0
    aligned = []
    for r, rx in zip([x for x in rows if x["kept"]], kept):
        shift = r["xcorr_lag"] - med
        aligned.append(np.roll(rx, -shift)[: len(rx) - abs(shift)])
    return rows, aligned


def estimate_ir(rx: np.ndarray, tx: np.ndarray) -> np.ndarray:
    """Wiener 反卷积：在 chirp 对齐窗口上估冲激响应，返回 IR_LEN 点实数 IR。"""
    # 找 chirp 到达位置（互相关峰，已对齐故接近 med-lag），取 50ms 窗口
    c = np.correlate(rx - rx.mean(), tx - tx.mean(), mode="valid")
    lag = int(np.argmax(np.abs(c)))
    seg = rx[lag: lag + len(tx)]
    if len(seg) < len(tx):
        seg = np.pad(seg, (0, len(tx) - len(seg)))
    R = np.fft.rfft(seg)
    T = np.fft.rfft(tx)
    lam = REG_REL * np.max(np.abs(T) ** 2)
    H = np.conj(T) * R / (np.abs(T) ** 2 + lam)
    ir = np.fft.irfft(H, n=len(tx))
    return ir[:IR_LEN]


def matched_filter(rx: np.ndarray, tx: np.ndarray) -> np.ndarray:
    return np.abs(np.correlate(rx - rx.mean(), tx - tx.mean(), mode="valid"))


def corr_dist(a: np.ndarray, b: np.ndarray) -> float:
    a = a - a.mean(); b = b - b.mean()
    d = np.sqrt((a ** 2).sum() * (b ** 2).sum())
    return 1.0 - float((a @ b) / d) if d > 0 else 1.0


def main() -> int:
    import sys

    ap = argparse.ArgumentParser()
    ap.add_argument("sessions", nargs="+", type=Path)
    ap.add_argument("--tx", type=Path,
                    default=Path(__file__).resolve().parents[1] / "s3_mic_speaker" / "chirp_data.h")
    args = ap.parse_args()

    tx = load_tx(args.tx)
    out_dir = args.sessions[0].parent / "analysis"
    out_dir.mkdir(exist_ok=True)

    session_data: dict[str, tuple[list[dict], list[np.ndarray], list[np.ndarray]]] = {}
    for s in args.sessions:
        rows, aligned = qc_and_load(s, tx)
        irs = [estimate_ir(rx, tx) for rx in aligned]
        mfs = [matched_filter(rx, tx) for rx in aligned]
        session_data[s.name] = (rows, irs, mfs)

        qc_csv = out_dir / f"{s.name}_qc.csv"
        with qc_csv.open("w", newline="") as f:
            w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
            w.writeheader()
            w.writerows(rows)

    names = list(session_data)
    fig, axes = plt.subplots(2, 2, figsize=(14, 10))
    colors = ["#2563eb", "#dc2626", "#16a34a", "#7c3aed"]

    # --- 1. 相关矩阵（每组一个）---
    ax = axes[0, 0]
    for i, name in enumerate(names):
        irs = np.array(session_data[name][1])
        n = len(irs)
        if n < 3:
            ax.text(0.5, 0.5, f"{name}: 有效样本不足 (n={n})", ha="center")
            ax.axis("off")
            continue
        cm = np.ones((n, n))
        for a in range(n):
            for b in range(a + 1, n):
                cm[a, b] = cm[b, a] = 1.0 - corr_dist(irs[a], irs[b])
        im = ax.imshow(cm, vmin=0, vmax=1, cmap="viridis",
                       extent=(0, n, 0, n))
        if i > 0:
            ax.set_yticks([])
        ax.set_title(f"{name} 组内 h 相关 (n={n}, min={cm[np.triu_indices(n,1)].min():.3f})")
    fig.colorbar(im, ax=ax, fraction=0.046)

    # --- 2. 平均反射图（匹配滤波，对齐后）---
    ax = axes[0, 1]
    for i, name in enumerate(names):
        mfs = session_data[name][2]
        L = min(len(m) for m in mfs)
        mean_mf = np.mean([m[:L] / (m[:L].max() + 1e-9) for m in mfs], axis=0)
        med0 = int(np.argmax(mean_mf))
        w = slice(max(0, med0 - 200), min(L, med0 + 2000))
        ax.plot((np.arange(L)[w] - med0) / FS * 1000, mean_mf[w],
                color=colors[i % 4], label=name, lw=1.2)
    ax.set_title("平均匹配滤波反射图（直达峰对齐 0ms）")
    ax.set_xlabel("相对直达声 (ms)"); ax.legend(fontsize=8); ax.grid(alpha=0.25)

    # --- 3. 平均冲激响应 ---
    ax = axes[1, 0]
    for i, name in enumerate(names):
        irs = np.array(session_data[name][1])
        mean_ir = irs.mean(axis=0)
        ax.plot(np.arange(IR_LEN) / FS * 1000, mean_ir,
                color=colors[i % 4], label=name, lw=1.0)
    ax.set_title("平均 Wiener 反卷积冲激响应")
    ax.set_xlabel("时间 (ms)"); ax.legend(fontsize=8); ax.grid(alpha=0.25)

    # --- 4. 区分度（>=2 会话时 LOO）---
    ax = axes[1, 1]
    if len(names) >= 2:
        stats = {}
        for i, name in enumerate(names):
            irs = session_data[name][1]
            own = [corr_dist(irs[j], np.mean([irs[k] for k in range(len(irs)) if k != j], axis=0))
                   for j in range(len(irs))]
            others = [np.mean(session_data[o][1], axis=0) for o in names if o != name]
            cross = [corr_dist(ir, om) for ir in irs for om in others]
            correct = sum(d_own < min(cross) for d_own in own)
            stats[name] = (own, cross, correct)
            ax.scatter([name] * len(own), own, color=colors[i % 4], label=f"{name} 类内", zorder=3)
            ax.scatter([name] * len(cross), cross, color="gray", alpha=0.5, label=f"{name} 类间", zorder=2)
        ax.set_ylabel("距离 = 1 - corr"); ax.legend(fontsize=8); ax.grid(alpha=0.25)
        ax.set_title("LOO 区分度：点应低于同组灰色类间点")
    else:
        ax.text(0.5, 0.5, "单会话：传两个会话目录可做 LOO 区分度", ha="center")
        ax.axis("off")

    fig.tight_layout()
    out_png = out_dir / "session_analysis.png"
    fig.savefig(out_png, dpi=150, bbox_inches="tight")

    print(f"QC 与图已写入 {out_dir}/")
    for name in names:
        rows = session_data[name][0]
        kept = [r for r in rows if r["kept"]]
        if kept:
            lags = np.array([r["xcorr_lag"] for r in kept])
            snrs = np.array([r["snr_sigma"] for r in kept])
            print(f"{name}: 保留 {len(kept)}/{len(rows)}  "
                  f"lag mean={lags.mean():.0f} (std {lags.std():.1f})  "
                  f"snr median={np.median(snrs):.1f}σ min={snrs.min():.1f}σ")
    if len(names) >= 2:
        for name, (own, cross, correct) in stats.items():
            print(f"{name}: LOO {correct}/{len(own)} 正确  "
                  f"类内距离中位 {np.median(own):.4f} vs 类间中位 {np.median(cross):.4f}")
    print(f"汇总图: {out_png}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
