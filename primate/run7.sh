#!/usr/bin/env bash
set -euo pipefail
umask 077
: "${1:?cards}" "${2:?folds}" "${3:?new output directory}"
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=${OMP_NUM_THREADS:-8}
d=$3
mkdir -- "$d"
cp -- "$1" "$d/cards"
cp -- "$2" "$d/folds"
python3 grid7.py >"$d/grid"
for y in 50 60 70 80 100 120 150 200 300 500; do
    export YATZY_CACHE=policy.bin
    if (( y != 50 )); then
        export YATZY_CACHE="$d/$y.bin"
        ./policies7 "$y" "$YATZY_CACHE" >"$d/utility$y"
    fi
    ./lapse7 "$d/cards" <"$d/grid" >"$d/raw$y"
    if (( y != 50 )); then
        zstd -q -1 --rm "$YATZY_CACHE" -o "$d/$y.zst"
    fi
done
python3 report7.py "$d" | tee "$d/sheets.txt"
python3 simulate7.py "$d"
python3 pairs7.py "$d/cards" "$d/folds" | tee "$d/pairs.txt"
