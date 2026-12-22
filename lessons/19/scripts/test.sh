#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
flags=(-O3 -march=native -fopenmp -Wall -Wextra)
case "${1:-}" in
    --sanitize) flags+=(-O1 -g -no-pie -fsanitize=address,undefined -fno-sanitize-recover=all)
        export ASAN_OPTIONS=halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 ;;
    ''|--full) ;;
    *) exit 2 ;;
esac
mkdir -p out
work=$(mktemp -d "$PWD/out/test.XXXXXXXX")
trap 'rm -rf "$work"' EXIT
mkdir "$work/out" "$work/scripts"
cp run.sh "$work/"
cp scripts/bench.sh "$work/scripts/"
printf '#!/usr/bin/env bash\nexit 0\n' > "$work/scripts/build.sh"
chmod +x "$work/scripts/build.sh"
for name in sgemm check; do
    gcc "${flags[@]}" "src/$name.c" -o "$work/out/$name" -lm
done
unset SGEMM_ISA SGEMM_MODE SGEMM_REPS OMP_NUM_THREADS OMP_THREAD_LIMIT OMP_PLACES OMP_PROC_BIND
python3 -u scripts/test_cases.py "$work" "${1:-quick}"
