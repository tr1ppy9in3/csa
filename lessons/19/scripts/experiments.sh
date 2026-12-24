#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
unset SGEMM_MODE SGEMM_REPS SGEMM_ISA SGEMM_WARMUP
unset OMP_NUM_THREADS OMP_THREAD_LIMIT OMP_PLACES OMP_PROC_BIND OMP_DYNAMIC

mkdir -p docs out
scripts/build.sh
D=$(mktemp -d out/exp.XXXXXXXX)
trap 'rm -rf "$D"' EXIT

CORES=$(lscpu -p=core,socket | grep -v '^#' | sort -u | wc -l)
LOGICAL=$(lscpu -p=cpu | grep -v '^#' | wc -l)
CFLAGS="-O3 -march=native -fopenmp -Wall -Wextra"

build_variant() {
    local out_bin="$1"
    shift
    read -r -a flags <<< "$CFLAGS"
    gcc "${flags[@]}" "$@" src/sgemm.c -o "$out_bin"
}

echo "schedule"
: > docs/exp_sched.txt
for sched in "static" "dynamic,1" "guided"; do
    bin="$D/sgemm_sched"
    build_variant "$bin" -DOMP_SCHED="$sched"
    for n in 1000 1025 1920; do
        out/check gen "$n" rand "$D/A.bin" 1
        out/check gen "$n" rand "$D/B.bin" 2
        OMP_NUM_THREADS="$CORES" OMP_PROC_BIND=close OMP_PLACES=cores \
            SGEMM_WARMUP=1 SGEMM_REPS=5 "$bin" "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin" \
            | tee -a docs/exp_sched.txt
        out/check cmp "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
    done
done

echo "blocking"
: > docs/exp_blocking.txt
out/check gen 1920 rand "$D/A1920.bin" 1
out/check gen 1920 rand "$D/B1920.bin" 2
out/check gen 4097 rand "$D/A4097.bin" 1
out/check gen 4097 rand "$D/B4097.bin" 2

run_block() {
    local tag="$1" kc="$2" mc="$3" nc="$4" n="$5" a="$6" b="$7"
    local bin="$D/sgemm_blk"
    build_variant "$bin" -DKC="$kc" -DMC_MAX="$mc" -DNC="$nc"
    local line
    line=$(OMP_NUM_THREADS="$CORES" OMP_PROC_BIND=close OMP_PLACES=cores \
        SGEMM_WARMUP=1 SGEMM_REPS=5 "$bin" "$n" "$a" "$b" "$D/C.bin")
    echo "exp=$tag $line" | tee -a docs/exp_blocking.txt
}

for kc in 128 192 256 384; do
    run_block "kc=$kc" "$kc" 240 4096 1920 "$D/A1920.bin" "$D/B1920.bin"
done
for mc in 120 180 240 360; do
    run_block "mc=$mc" 256 "$mc" 4096 1920 "$D/A1920.bin" "$D/B1920.bin"
done
for nc in 1024 2048 4096; do
    run_block "nc=$nc" 256 240 "$nc" 1920 "$D/A1920.bin" "$D/B1920.bin"
    run_block "nc=$nc" 256 240 "$nc" 4097 "$D/A4097.bin" "$D/B4097.bin"
done

echo "vectorization"
{
    echo "gcc vec report"
    gcc -O3 -march=native -fopenmp -fopt-info-vec-optimized -fopt-info-vec-missed -c src/sgemm.c -o "$D/sgemm_vec.o" 2>&1 \
        | grep -E 'src/sgemm\.c:(87|88|89|90|91|92|93|94|95|167|168|169|170|171|172|173|174):|kernel_generic|sgemm_ikj' || true
    echo "objdump kernel_generic"
    objdump -d "$D/sgemm_vec.o" | awk '/<kernel_generic>:/,/^$/' | head -n 60 || true
    echo "kernel_avx512 rsp refs"
    objdump -d "$D/sgemm_vec.o" | awk '/<kernel_avx512>:/,/^$/' | grep -c '%rsp' || true
} | tee docs/exp_vec.txt

echo "small matrices"
: > docs/exp_small.txt
for n in 1 4 7 16 32 64 128 257; do
    out/check gen "$n" rand "$D/A.bin" 1
    out/check gen "$n" rand "$D/B.bin" 2
    for cfg in "ikj:1" "opt:1" "opt:$CORES"; do
        mode="${cfg%%:*}"
        thr="${cfg##*:}"
        SGEMM_MODE="$mode" OMP_NUM_THREADS="$thr" OMP_PROC_BIND=close OMP_PLACES=cores \
            SGEMM_WARMUP=1 SGEMM_REPS=9 ./run.sh "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin" \
            | tee -a docs/exp_small.txt
    done
done

echo "perf stat"
: > docs/exp_perf_counters.txt
if command -v perf >/dev/null 2>&1 && perf stat -e cycles:u true >/dev/null 2>&1; then
    for t in 1 "$CORES" "$LOGICAL"; do
        places=cores; [ "$t" -gt "$CORES" ] && places=threads
        echo "threads=$t places=$places n=1920" | tee -a docs/exp_perf_counters.txt
        perf stat -e cycles:u,instructions:u,cache-references:u,cache-misses:u,context-switches \
            env OMP_NUM_THREADS="$t" OMP_PROC_BIND=close OMP_PLACES="$places" SGEMM_WARMUP=0 SGEMM_REPS=3 \
            ./run.sh 1920 "$D/A1920.bin" "$D/B1920.bin" "$D/C.bin" 2>&1 | tee -a docs/exp_perf_counters.txt
    done
else
    echo "perf unavailable" | tee docs/exp_perf_counters.txt
fi
