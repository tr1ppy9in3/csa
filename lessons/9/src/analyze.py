import statistics as st, sys, glob, os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

out, docs = sys.argv[1], sys.argv[2]
freqs = [float(l.split()[1]) for l in open(f"{out}/freq.txt")]
ghz = st.median(freqs)

def load(pattern):
    runs = [[l.split() for l in open(f) if l.strip()] for f in sorted(glob.glob(pattern))]
    return runs

def human(kb):
    kb = int(kb)
    if kb >= 1048576: return f"{kb/1048576:g} ГБ"
    if kb >= 1024: return f"{kb/1024:g} МБ"
    return f"{kb} КБ"

lat = load(f"{out}/raw/memlat_run*.csv")
sizes = [int(r[0]) for r in lat[0]]
lines = [f"# частота (медиана из {len(freqs)}): {ghz:.2f} ГГц, разброс {min(freqs):.2f}-{max(freqs):.2f}",
         f"# прогонов: {len(lat)}",
         "size_kb  size      ns_median  ns_min   ns_max   cycles"]
lat_med = []
for i, kb in enumerate(sizes):
    v = [float(run[i][1]) for run in lat]
    m = st.median(v); lat_med.append(m)
    lines.append(f"{kb:<8} {human(kb):<9} {m:9.3f}  {min(v):7.3f}  {max(v):7.3f}  {m*ghz:7.1f}")
open(f"{out}/memlat_summary.txt", "w").write("\n".join(lines) + "\n")

bw = load(f"{out}/raw/bw_run*.csv")
bl = [f"# прогонов: {len(bw)}", "size_kb  size      read_med  read_min-max    write_med  write_min-max"]
rmed, wmed = [], []
for i, kb in enumerate(sizes):
    r = [float(run[i][1]) for run in bw]; w = [float(run[i][2]) for run in bw]
    rmed.append(st.median(r)); wmed.append(st.median(w))
    bl.append(f"{kb:<8} {human(kb):<9} {rmed[-1]:8.2f}  {min(r):6.2f}-{max(r):6.2f}   {wmed[-1]:8.2f}  {min(w):6.2f}-{max(w):6.2f}")
open(f"{out}/bandwidth_summary.txt", "w").write("\n".join(bl) + "\n")

caches = [(48, "L1d 48 КБ"), (2048, "L2 2 МБ"), (266240, "L3 260 МБ")]

def marks(ax):
    for kb, name in caches:
        ax.axvline(kb, color="gray", ls="--", lw=1)
        ax.text(kb, ax.get_ylim()[1], " " + name, rotation=90, va="top", fontsize=8, color="gray")

ticks = [4, 16, 64, 256, 1024, 4096, 16384, 65536, 262144, 1048576]
fig, ax = plt.subplots(figsize=(9, 5))
ax.plot(sizes, lat_med, "o-")
ax.set_xscale("log", base=2); ax.set_yscale("log")
ax.set_xticks(ticks, [human(t) for t in ticks])
ax.set_xlabel("размер массива"); ax.set_ylabel("латентность, нс (лог.)")
ax.grid(True, which="both", alpha=.3); marks(ax)
sec = ax.secondary_yaxis("right", functions=(lambda x: x*ghz, lambda x: x/ghz)); sec.set_ylabel(f"такты при {ghz:.2f} ГГц")
ax.set_title("Pointer chasing, медиана 5 прогонов")
fig.tight_layout(); fig.savefig(f"{out}/memory-latency.png", dpi=150)

fig, ax = plt.subplots(figsize=(9, 5))
ax.plot(sizes, rmed, "o-", label="чтение")
ax.plot(sizes, wmed, "s-", label="запись")
ax.set_xscale("log", base=2)
ax.set_xticks(ticks, [human(t) for t in ticks])
ax.set_xlabel("размер массива"); ax.set_ylabel("ГБ/с"); ax.legend()
ax.grid(True, which="both", alpha=.3); marks(ax)
ax.set_title("Пропускная способность, 1 ядро, медиана 5 прогонов")
fig.tight_layout(); fig.savefig(f"{out}/memory-bandwidth.png", dpi=150)
rows = [l.split() for l in open(f"{out}/memlat_orig.csv")]
es = [int(r[0]) for r in rows]; ns = [float(r[1]) for r in rows]
plt.figure(); plt.plot(es, ns, "o-"); plt.xlabel("размер массива, 2^N байт"); plt.ylabel("латентность, нс")
plt.xticks(es); plt.grid(True); plt.savefig(f"{out}/memory-latency-orig.png", dpi=150)

import shutil
shutil.copy(f"{out}/memlat_summary.txt", f"{docs}/result_memlat.txt")
shutil.copy(f"{out}/bandwidth_summary.txt", f"{docs}/result_bandwidth.txt")
shutil.copy(f"{out}/memlat_orig.csv", f"{docs}/result_memlat_orig.txt")
shutil.copy(f"{out}/bandwidth_orig.txt", f"{docs}/result_bandwidth_orig.txt")
shutil.copy(f"{out}/freq.txt", f"{docs}/result_freq.txt")
print(open(f"{out}/memlat_summary.txt").read()); print(open(f"{out}/bandwidth_summary.txt").read())
