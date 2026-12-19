import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

out = sys.argv[1]
for name, fn in (("4096", "assoc_4096.csv"), ("4160", "assoc_4160.csv")):
    rows = [l.split() for l in open(f"{out}/{fn}")]
    plt.plot([int(r[0]) for r in rows], [float(r[1]) for r in rows], "o-",
             label="шаг 4096" if name == "4096" else "шаг 4096+64")
plt.xlabel("k адресов в круге")
plt.ylabel("нс на загрузку")
plt.grid(True); plt.legend()
plt.savefig(sys.argv[2] + "/assoc.png", dpi=150)
plt.clf()

rows = [l.split() for l in open(f"{out}/mlp.csv")]
ms = [int(r[0]) for r in rows]
plt.plot(ms, [float(r[1]) for r in rows], "o-", label="4 КБ страницы")
rows = [l.split() for l in open(f"{out}/mlp_huge.csv")]
plt.plot(ms, [float(r[1]) for r in rows], "s-", label="огромные страницы")
plt.legend()
plt.xscale("log", base=2)
plt.xlabel("число цепочек m")
plt.ylabel("Мзагрузок/с")
plt.grid(True)
plt.savefig(sys.argv[2] + "/mlp.png", dpi=150)
