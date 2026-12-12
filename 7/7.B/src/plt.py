import csv
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

rows = []
with open("data/part_b.csv") as f:
    for r in csv.DictReader(f):
        rows.append(r)

funcs = ["absdiff", "relu", "max"]
dtypes = ["rand", "const", "alt"]

fig, axes = plt.subplots(1, 3, figsize=(13, 4.5), sharey=True)
x = np.arange(len(dtypes))
w = 0.25

for ax, fn in zip(axes, funcs):
    sub = {r["data"]: r for r in rows if r["func"] == fn}
    v_if   = [float(sub[d]["if"])      for d in dtypes]
    v_tern = [float(sub[d]["ternary"]) for d in dtypes]
    v_mask = [float(sub[d]["mask"])    for d in dtypes]

    ax.bar(x - w, v_if,   width=w, label="if (branchy/jcc)")
    ax.bar(x,     v_tern, width=w, label="ternary (cmov)")
    ax.bar(x + w, v_mask, width=w, label="mask (sar/bit)")
    ax.set_xticks(x)
    ax.set_xticklabels(dtypes)
    ax.set_title(fn)
    ax.set_xlabel("Тип данных")
    ax.grid(axis="y", linestyle=":", alpha=0.6)
    ax.legend(fontsize=8)

axes[0].set_ylabel("Время, нс / элемент")
plt.tight_layout()
plt.savefig("data/small-branches.png", dpi=150)
print("Saved: data/small-branches.png")
