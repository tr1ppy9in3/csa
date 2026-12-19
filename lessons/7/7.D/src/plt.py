import csv
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ns, b, bl, pf, ey = [], [], [], [], []
with open("data/part_d.csv") as f:
    for r in csv.DictReader(f):
        ns.append(int(r["n"]))
        b.append(float(r["branchy"]))
        bl.append(float(r["branchless"]))
        pf.append(float(r["prefetch"]))
        ey.append(float(r["eytzinger"]))

plt.figure(figsize=(8, 5))
plt.plot(ns, b,  "o-", label="branchy (jcc)")
plt.plot(ns, bl, "s-", label="branchless (mask)")
plt.plot(ns, pf, "^-", label="branchless + prefetch")
plt.plot(ns, ey, "d-", label="Eytzinger + prefetch")
plt.xscale("log", base=2)
plt.xlabel("Размер массива N (лог. шкала)")
plt.ylabel("Время, нс / запрос")
plt.title("Бинарный поиск: зависимость времени от размера массива")
plt.grid(True, which="both", linestyle=":", alpha=0.6)
plt.legend()
plt.tight_layout()
plt.savefig("data/binary-search.png", dpi=150)
