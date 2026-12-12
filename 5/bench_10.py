import subprocess, time, statistics, sys

cmd = sys.argv[1:]
times = []
for i in range(10):
    t0 = time.perf_counter()
    subprocess.run(["taskset", "-c", "2"] + cmd, stdout=subprocess.DEVNULL, check=True)
    dt = time.perf_counter() - t0
    times.append(dt)
    print(f"run {i+1:2d}: {dt:.4f} s", flush=True)
    if i < 9:
        time.sleep(1.0)

s = sorted(times)
med = statistics.median(s)
mean = statistics.mean(s)
std = statistics.stdev(s)
q1 = statistics.median(s[:5])
q3 = statistics.median(s[5:])
iqr = q3 - q1
cv = (std / mean) * 100.0
print(f"\nmin={s[0]:.4f}  median={med:.4f}  max={s[-1]:.4f}  IQR={iqr:.4f}  CV={cv:.2f}%")
