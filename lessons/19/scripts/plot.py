#!/usr/bin/env python3
import math
import re
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

DOCS = Path(__file__).resolve().parent.parent / "docs"


def peak_runs():
    path = DOCS / "result_peak.txt"
    if not path.exists():
        return []
    text = path.read_text()
    return [(int(t), float(g)) for t, g in re.findall(r"threads=(\d+).*?peak=([\d.]+)", text)]


def runs(name):
    path = DOCS / name
    if not path.exists():
        raise SystemExit(f"missing {name}")
    out = [dict(re.findall(r"(\w+)=([^\s]+)", line))
           for line in path.read_text().splitlines() if line.startswith("mode=")]
    if not out:
        raise SystemExit(f"empty {name}")
    return out


def gflops_value(row, t_key):
    n = int(row["n"])
    t = float(row[t_key])
    return 2.0 * (n ** 3) / t / 1e9 if t > 0 else float(row["gflops"])


def save(name):
    plt.tight_layout()
    plt.savefig(DOCS / name, dpi=130, bbox_inches="tight")
    plt.close()


def perf():
    data = runs("result_perf.txt")
    sizes = sorted({int(r["n"]) for r in data})
    par_threads = max(int(r["threads"]) for r in data if r["mode"] == "opt")
    series = [
        ("ijk", 1, "ijk/1"),
        ("ikj", 1, "ikj/1"),
        ("opt", 1, "opt/1"),
    ]
    if par_threads > 1:
        series.append(("opt", par_threads, f"opt/{par_threads}"))

    fig, ax = plt.subplots(figsize=(9, 5))
    width = 0.8 / len(series)
    for idx, (mode, thr, label) in enumerate(series):
        rows = {int(r["n"]): r for r in data if r["mode"] == mode and int(r["threads"]) == thr}
        if not rows:
            continue
        xs, ys, err_lo, err_hi = [], [], [], []
        for xi, n in enumerate(sizes):
            if n not in rows:
                continue
            r = rows[n]
            g = float(r["gflops"])
            g_lo = gflops_value(r, "max") if "max" in r else g
            g_hi = gflops_value(r, "min") if "min" in r else g
            xs.append(xi + (idx - (len(series) - 1) / 2) * width)
            ys.append(g)
            err_lo.append(max(0.0, g - g_lo))
            err_hi.append(max(0.0, g_hi - g))
        bars = ax.bar(xs, ys, width, yerr=[err_lo, err_hi], capsize=3, label=label)
        for bar, y in zip(bars, ys):
            ax.text(bar.get_x() + bar.get_width() / 2, y * 1.12, f"{y:.1f}",
                    ha="center", va="bottom", fontsize=7, rotation=90)

    ax.set_xticks(range(len(sizes)), [str(n) for n in sizes])
    ax.set_yscale("log")
    ax.set_xlabel("N")
    ax.set_ylabel("GFLOPS (лог. шкала, min–max)")
    ax.set_title("Сравнение версий SGEMM")
    ax.grid(axis="y", which="both", linestyle=":", alpha=0.5)
    ax.legend(bbox_to_anchor=(1.02, 1), loc="upper left", borderaxespad=0)
    save("perf.png")


def scaling():
    data = sorted(runs("result_scaling.txt"), key=lambda r: int(r["threads"]))
    t = [int(r["threads"]) for r in data]
    g = [float(r["gflops"]) for r in data]
    err_lo = [max(0.0, float(r["gflops"]) - gflops_value(r, "max")) for r in data]
    err_hi = [max(0.0, gflops_value(r, "min") - float(r["gflops"])) for r in data]

    peaks = peak_runs()
    cores = peaks[-1][0] if peaks else max(t)
    ideal_t = [x for x in t if x <= cores]
    best_idx = max(range(len(g)), key=lambda i: g[i])

    fig, ax = plt.subplots(figsize=(8, 5))
    ax.errorbar(t, g, yerr=[err_lo, err_hi], fmt="o-", capsize=4, label="измерено (медиана, min–max)")
    ax.plot(t[best_idx], g[best_idx], "s", markersize=9, color="tab:red",
            label=f"лучший: {g[best_idx]:.1f} GFLOPS ({t[best_idx]} пот.)")
    if ideal_t:
        ax.plot(ideal_t, [g[0] / t[0] * x for x in ideal_t], "--",
                label=f"идеально (до {cores} физ. ядер)")
    ax.set_xticks(t)
    ax.set_xlabel("фактические потоки OpenMP")
    ax.set_ylabel(f"GFLOPS, N={data[0]['n']}")
    ax.set_title(f"Масштабирование SGEMM (N={data[0]['n']}, {data[0].get('isa', '?')})")
    ax.grid(True, linestyle=":", alpha=0.5)
    ax.legend(bbox_to_anchor=(1.02, 1), loc="upper left", borderaxespad=0)
    save("scaling.png")


def roofline():
    peaks = peak_runs()
    bw_path = DOCS / "result_bw.txt"
    if not peaks or not bw_path.exists():
        out = DOCS / "roofline.png"
        if out.exists():
            out.unlink()
        print("skip roofline.png: no peak/bw data")
        return

    bw = float(re.search(r"triad=([\d.]+)", bw_path.read_text()).group(1))
    peak = peaks[-1][1]
    scaling_rows = runs("result_scaling.txt")
    best_row = max(scaling_rows, key=lambda r: float(r["gflops"]))
    n = int(best_row["n"])
    kc = int(best_row.get("kc", 256))
    nc = int(best_row.get("nc", 4096))
    got = float(best_row["gflops"])

    passes_k = math.ceil(n / kc)
    passes_j = math.ceil(n / nc)
    traffic = 4 * n * n * (2 * passes_k + passes_j + 1)
    intensity = 2 * (n ** 3) / traffic
    ridge = peak / bw
    roof_at_i = min(peak, bw * intensity)
    pct_roof = 100.0 * got / roof_at_i
    pct_peak = 100.0 * got / peak

    xs = [2 ** (k / 8) for k in range(-16, 81)]
    fig, ax = plt.subplots(figsize=(8.5, 5.2))
    ax.loglog(xs, [min(peak, bw * x) for x in xs], linewidth=2,
              label=f"эмпирическая крыша ({bw:.1f} ГБ/с, {peak:.1f} GFLOPS)")
    ax.axvline(ridge, color="gray", linestyle="--", linewidth=1,
               label=f"излом: {ridge:.1f} FLOP/байт")
    ax.plot(intensity, got, "o", markersize=8, color="tab:red",
            label=f"SGEMM N={n} ({best_row['threads']} пот.): {got:.1f} GFLOPS")
    ax.annotate(f"{got:.1f} GFLOPS\n{pct_roof:.1f}% крыши\n{pct_peak:.1f}% пика",
                xy=(intensity, got), xytext=(intensity * 1.25, got * 0.65),
                arrowprops=dict(arrowstyle="->", color="tab:red"), fontsize=8)
    ax.text(0.5, bw * 0.5 * 1.6, "ограничено памятью", fontsize=8, color="gray")
    ax.text(ridge * 1.3, peak * 1.12, "ограничено вычислениями", fontsize=8, color="gray")
    ax.set_xlabel("арифметическая интенсивность, FLOP/байт")
    ax.set_ylabel("GFLOPS")
    ax.set_title(f"Roofline (модель: KC={kc}, NC={nc}, I={intensity:.1f} FLOP/байт)")
    ax.grid(True, which="both", linestyle=":", alpha=0.5)
    ax.legend(bbox_to_anchor=(1.02, 1), loc="upper left", borderaxespad=0)
    save("roofline.png")
    print(f"N={n} KC={kc} NC={nc} I={intensity:.1f} FLOP/байт, излом {ridge:.1f}, "
          f"крыша в точке {roof_at_i:.1f}, получено {got:.1f} ({pct_roof:.1f}% крыши, {pct_peak:.1f}% пика)")


if __name__ == "__main__":
    perf()
    scaling()
    roofline()
