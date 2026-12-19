import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

def load_csv(path):
    res = {"rand": [], "sorted": []}
    with open(path) as f:
        for row in csv.DictReader(f):
            res[row["order"]].append({
                "p": int(row["p"]),
                "branchy": float(row["branchy"]),
                "ternary": float(row["ternary"]),
                "arith": float(row["arith"]),
                "all": float(row["all"]),
            })
    return res

large = load_csv("data/part_a_large.csv")
small = load_csv("data/part_a_small.csv")

for name, d in [("N=1000000", large), ("N=1000", small)]:
    print(f"=== {name} ===")
    for ord_name in ["rand", "sorted"]:
        for r in d[ord_name]:
            if r["p"] in (0, 50, 100):
                print(f"{ord_name:6s} P={r['p']:3d}: branchy={r['branchy']:.3f}  ternary={r['ternary']:.3f}  arith={r['arith']:.3f}  all={r['all']:.3f}")

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))

for ax, data, title in [(ax1, large, "N = 1 000 000"), (ax2, small, "N = 1 000")]:
    p_r = [r["p"] for r in data["rand"]]
    ax.plot(p_r, [r["branchy"] for r in data["rand"]], "o-", label="branchy (rand)")
    ax.plot(p_r, [r["ternary"] for r in data["rand"]], "s--", label="ternary/cmov (rand)")
    ax.plot(p_r, [r["arith"]   for r in data["rand"]], "^:", label="arith/cmov (rand)")
    ax.plot(p_r, [r["all"]     for r in data["rand"]], "k-", linewidth=1.2, label="all (baseline)")
    ax.plot(p_r, [r["branchy"] for r in data["sorted"]], "d-", label="branchy (sorted)")
    ax.set_xlabel("Порог P")
    ax.set_ylabel("Время, нс / элемент")
    ax.set_title(title)
    ax.grid(True, linestyle=":", alpha=0.6)
    ax.legend(fontsize=8)

plt.tight_layout()
plt.savefig("data/branch-time.png", dpi=150)
