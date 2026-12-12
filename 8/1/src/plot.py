import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

src, dst = sys.argv[1], sys.argv[2]
labels, times, sizes = [], [], []
for line in open(src):
    p = line.split()
    if len(p) >= 3:
        labels.append(p[0]); times.append(float(p[1])); sizes.append(int(p[2]))

fig, ax = plt.subplots(figsize=(7, 4))
bars = ax.bar(labels, times, color="#4C72B0")
for bar, t in zip(bars, times):
    ax.text(bar.get_x() + bar.get_width() / 2, t, f"{t:.3f}", ha="center", va="bottom", fontsize=9)
ax.set_xlabel("Флаги компиляции")
ax.set_ylabel("Время, нс на элемент (медиана из 5)")
ax.set_title("add_arrays, N = 1 000 000")
ax.set_ylim(0, max(times) * 1.15)
ax.grid(axis="y", alpha=0.3)
fig.tight_layout()
fig.savefig(dst, dpi=150)
print("saved", dst)
