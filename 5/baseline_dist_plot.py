import re, sys, statistics
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

in_path = sys.argv[1] if len(sys.argv) > 1 else "build/baseline_10runs.txt"
out_path = sys.argv[2] if len(sys.argv) > 2 else "build/baseline_dist.png"

runs, times = [], []
with open(in_path) as f:
    for line in f:
        m = re.search(r"run\s+(\d+):\s+([0-9.]+)\s+s", line)
        if m:
            runs.append(int(m.group(1)))
            times.append(float(m.group(2)))

med = statistics.median(times)

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(10, 4), gridspec_kw={"width_ratios": [2.2, 1]})

ax1.bar(runs, times, color="#4C72B0", alpha=0.85, edgecolor="black")
ax1.axhline(med, color="#C44E52", linestyle="--", linewidth=1.5, label=f"Median = {med:.3f} s")
ax1.set_xticks(runs)
ax1.set_xlabel("Номер запуска")
ax1.set_ylabel("Время, с")
ax1.set_title("Время по запускам")
ax1.grid(axis="y", linestyle=":", alpha=0.6)
ax1.legend()

ax2.boxplot(times, vert=True, widths=0.4, patch_artist=True,
            boxprops=dict(facecolor="#55A868", alpha=0.6),
            medianprops=dict(color="#C44E52", linewidth=2))
ax2.scatter([1] * len(times), times, color="black", s=25, zorder=3)
ax2.set_xticks([1])
ax2.set_xticklabels(["Распределение"])
ax2.set_ylabel("Время, с")
ax2.set_title("Boxplot")
ax2.grid(axis="y", linestyle=":", alpha=0.6)

plt.tight_layout()
plt.savefig(out_path, dpi=150)
