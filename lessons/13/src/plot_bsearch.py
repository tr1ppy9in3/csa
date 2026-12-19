import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
src, dst = sys.argv[1], sys.argv[2]
rows = [l.strip().split(",") for l in open(src, encoding="utf-8") if l[0].isdigit()]
x = [int(r[1]) for r in rows]
for i, name in enumerate(["std", "branchless", "Eytzinger", "B-дерево (16)"]):
    plt.plot(x, [float(r[2 + i]) for r in rows], marker="o", ms=3, label=name)
plt.xscale("log", base=2); plt.yscale("log")
plt.xlabel("n"); plt.ylabel("нс на запрос"); plt.grid(True, which="both", alpha=.3); plt.legend()
plt.tight_layout(); plt.savefig(dst, dpi=130)
