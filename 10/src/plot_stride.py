import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

rows = [line.split() for line in open(sys.argv[1])]
ss = [int(r[0]) for r in rows]
ns = [float(r[1]) for r in rows]

plt.plot(ss, ns, "o-")
plt.xscale("log", base=2)
plt.xlabel("шаг, байт")
plt.ylabel("нс на обращение")
plt.grid(True)
plt.savefig(sys.argv[2], dpi=150)
