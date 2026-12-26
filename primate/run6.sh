#!/usr/bin/env bash
set -euo pipefail
if [ "$#" != 3 ]; then
    echo "Usage: bash run6.sh cards.txt folds.txt new-output-directory" >&2
    exit 2
fi
cards=$1
folds=$2
out=$3
umask 077
mkdir "$out"
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-8}
export OPENBLAS_NUM_THREADS=1
python3 grid6.py > "$out/grid"
./lapse "$cards" < "$out/grid" > "$out/raw"
python3 fit6.py "$folds" "$out/raw" "$out/proposals"
awk '{print $6,$7,$8}' "$out/proposals" > "$out/points"
./lapse "$cards" < "$out/points" > "$out/refined"
python3 report6.py "$folds" "$out/raw" "$out/proposals" "$out/refined" | tee "$out/summary"
