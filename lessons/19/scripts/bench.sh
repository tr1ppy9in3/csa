#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
unset SGEMM_MODE SGEMM_REPS SGEMM_ISA SGEMM_WARMUP
unset OMP_NUM_THREADS OMP_THREAD_LIMIT OMP_PLACES OMP_PROC_BIND OMP_DYNAMIC

scripts/build.sh
mkdir -p docs out
D=$(mktemp -d out/bench.XXXXXXXX)
trap 'rm -rf "$D"' EXIT

CORES=$(lscpu -p=core,socket | grep -v '^#' | sort -u | wc -l)
LOGICAL=$(lscpu -p=cpu | grep -v '^#' | wc -l)
if [ "$CORES" -lt 1 ]; then CORES=1; fi
if [ "$LOGICAL" -lt "$CORES" ]; then LOGICAL="$CORES"; fi

{ lscpu; gcc --version; free -h; uname -a; } > out/system.txt
{
    echo "cores_physical=$CORES"
    echo "cpus_logical=$LOGICAL"
    lscpu | grep -E '^(Architecture|Model name|CPU\(s\)|Thread\(s\) per core|Core\(s\) per socket|Socket\(s\)|L1d cache|L2 cache|L3 cache|Flags):' || true
    gcc --version | head -n 1
    free -h | grep -E '^(Mem|Swap):' || true
    uname -srmo
    echo "python3=$(python3 --version 2>&1)"
    python3 -c 'import matplotlib; print("matplotlib=" + matplotlib.__version__)' 2>/dev/null || echo "matplotlib=missing"
    echo "cflags=${CFLAGS:--O3 -march=native -fopenmp -Wall -Wextra}"
    echo "seed_a=1 seed_b=2"
} > docs/system_summary.txt

mapfile -t avail_isas < <(SGEMM_LIST_ISA=1 ./run.sh)
has_isa() {
    local target="$1" x
    for x in "${avail_isas[@]}"; do
        [ "$x" = "$target" ] && return 0
    done
    return 1
}

gen() { out/check gen "$1" "$2" "$3" "$4"; }
verify() {
    local result status=0
    result=$(out/check cmp "$1" "$D/A.bin" "$D/B.bin" "$D/C.bin" 2>&1) || status=$?
    echo "n=$1 $2 $result" >> docs/result_correctness.txt
    echo "n=$1 $2 $result"
    return "$status"
}

run_and_record() {
    local out_file="$1"
    shift
    local line status=0
    line=$("$@") || status=$?
    [ "$status" -eq 0 ] || return "$status"
    echo "$line" >> "$out_file"
    echo "$line"
}

: > docs/result_correctness.txt
for n in 1 7 64 257 1000 1023 1025 1920; do
    gen "$n" rand "$D/A.bin" 1; gen "$n" rand "$D/B.bin" 2
    ./run.sh "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
    verify "$n" rand
done
for kind in zero eye neg; do
    for n in 1 7 257; do
        gen "$n" "$kind" "$D/A.bin" 1; gen "$n" rand "$D/B.bin" 2
        ./run.sh "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
        verify "$n" "$kind"
    done
done

for isa in avx512 avx2 generic; do
    if ! has_isa "$isa"; then
        echo "SKIP isa=$isa reason=unsupported" | tee -a docs/result_correctness.txt
        continue
    fi
    for n in 1 7 64 257 1000 1023 1025 1920; do
        gen "$n" rand "$D/A.bin" 1; gen "$n" rand "$D/B.bin" 2
        SGEMM_ISA="$isa" ./run.sh "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
        verify "$n" "isa=$isa"
    done
done

gen 64 rand "$D/A.bin" 1; gen 64 rand "$D/B.bin" 2; gen 200 rand "$D/C.bin" 3
before=$(sha256sum "$D/A.bin" "$D/B.bin")
./run.sh 64 "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
[ "$before" = "$(sha256sum "$D/A.bin" "$D/B.bin")" ] || { echo "input files changed"; exit 1; }
[ "$(stat -c %s "$D/C.bin")" -eq $((64 * 64 * 4)) ] || { echo "wrong C.bin size"; exit 1; }
echo "overwrite: PASS, inputs unchanged: PASS" | tee -a docs/result_correctness.txt

: > docs/result_perf.txt
for n in 257 1000 1920; do
    gen "$n" rand "$D/A.bin" 1; gen "$n" rand "$D/B.bin" 2
    for mode in ijk ikj opt; do
        run_and_record docs/result_perf.txt \
            env SGEMM_MODE="$mode" OMP_NUM_THREADS=1 OMP_PROC_BIND=close OMP_PLACES=cores SGEMM_WARMUP=1 SGEMM_REPS=7 \
            ./run.sh "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin"
        out/check cmp "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
    done
    run_and_record docs/result_perf.txt \
        env SGEMM_MODE=opt OMP_NUM_THREADS="$CORES" OMP_PROC_BIND=close OMP_PLACES=cores SGEMM_WARMUP=1 SGEMM_REPS=7 \
        ./run.sh "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin"
    out/check cmp "$n" "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
done

mapfile -t thread_list < <(printf '%s\n' 1 2 4 "$CORES" "$LOGICAL" | sort -nu)
: > docs/result_scaling.txt
for t in "${thread_list[@]}"; do
    places=cores; [ "$t" -gt "$CORES" ] && places=threads
    run_and_record docs/result_scaling.txt \
        env OMP_NUM_THREADS="$t" OMP_PROC_BIND=close OMP_PLACES="$places" SGEMM_WARMUP=1 SGEMM_REPS=9 \
        ./run.sh 1920 "$D/A.bin" "$D/B.bin" "$D/C.bin"
    out/check cmp 1920 "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
done

: > docs/result_isa.txt
for isa in avx512 avx2 generic; do
    if ! has_isa "$isa"; then
        echo "SKIP isa=$isa reason=unsupported" | tee -a docs/result_isa.txt
        continue
    fi
    run_and_record docs/result_isa.txt \
        env SGEMM_ISA="$isa" SGEMM_WARMUP=1 SGEMM_REPS=7 \
        ./run.sh 1920 "$D/A.bin" "$D/B.bin" "$D/C.bin"
    out/check cmp 1920 "$D/A.bin" "$D/B.bin" "$D/C.bin" > /dev/null
done

OMP_NUM_THREADS="$CORES" OMP_PROC_BIND=close OMP_PLACES=cores out/bw | tee docs/result_bw.txt

: > docs/result_peak.txt
peak_ok=0
for t in 1 "$CORES"; do
    rc=0
    line=$(OMP_NUM_THREADS="$t" OMP_PROC_BIND=close OMP_PLACES=cores out/peak 2>&1) || rc=$?
    if [ "$rc" -eq 0 ]; then
        echo "$line" | tee -a docs/result_peak.txt
        peak_ok=1
    elif [ "$rc" -eq 2 ]; then
        echo "SKIP peak threads=$t reason=unsupported ($line)" | tee -a docs/result_peak.txt
    else
        echo "FAIL peak threads=$t rc=$rc: $line" >&2
        exit "$rc"
    fi
done

if [ "$peak_ok" -eq 0 ]; then
    rm -f docs/roofline.png
fi

if python3 -c 'import matplotlib' 2>/dev/null; then
    python3 scripts/plot.py
else
    echo "matplotlib missing; install python3-matplotlib"
fi
