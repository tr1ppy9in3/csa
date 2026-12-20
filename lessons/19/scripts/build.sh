#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p out

CC="${CC:-gcc}"
CFLAGS="${CFLAGS:--O3 -march=native -fopenmp -Wall -Wextra}"
build_sig="$CC"$'\n'"$CFLAGS"$'\n'"$(sha256sum scripts/build.sh | awk '{print $1}')"

if [ "$#" -gt 0 ]; then
    targets=("$@")
else
    targets=(sgemm check bw peak)
fi

shopt -s nullglob
headers=(src/*.h)
shopt -u nullglob

for target in "${targets[@]}"; do
    case "$target" in
        sgemm|bw|peak) libs=() ;;
        check) libs=(-lm) ;;
        *)
            echo "unknown target: $target" >&2
            exit 2
            ;;
    esac

    src="src/$target.c"
    bin="out/$target"
    stamp="out/.stamp.$target"
    need=0

    if [ ! -x "$bin" ] || [ ! -f "$stamp" ] || [ "$(cat "$stamp")" != "$build_sig" ]; then
        need=1
    elif [ "$src" -nt "$bin" ] || [ scripts/build.sh -nt "$bin" ]; then
        need=1
    else
        for h in "${headers[@]}"; do
            if [ "$h" -nt "$bin" ]; then
                need=1
                break
            fi
        done
    fi

    if [ "$need" -eq 0 ]; then
        continue
    fi

    tmp="out/.${target}.tmp.$$"
    read -r -a cflags_arr <<< "$CFLAGS"
    if "$CC" "${cflags_arr[@]}" "$src" -o "$tmp" "${libs[@]}"; then
        mv -f "$tmp" "$bin"
        printf '%s\n' "$build_sig" > "$stamp"
    else
        rc=$?
        rm -f "$tmp" "$bin" "$stamp"
        exit "$rc"
    fi
done
