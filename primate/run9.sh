#!/usr/bin/env bash
# Conditional comparison at Y=200, alpha=.15, beta=0, epsilon=.006.
set -euo pipefail
umask 077
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-8} OPENBLAS_NUM_THREADS=1
v7=$1
v8=$2
d=$3
mkdir -- "$d"
export YATZY_CACHE="$d/policy.bin"
zstd -qd --sparse "$v7/200.zst" -o "$YATZY_CACHE"
./tables9 200 "$d/table.bin" >"$d/check"
python3 grid9.py >"$d/grid"
split -l 166 -d "$d/grid" "$d/part"
for part in "$d"/part[0-9][0-9];do
    ./time9 "$v7/cards" "$d/table.bin" 200 .15 .006 <"$part" >"$part.out"
done
paste "$d"/part[0-9][0-9].out >"$d/raw"
python3 report9.py "$d" "$v7" "$v8"
./sim9 300000 "$d/table.bin" 200 .15 .006 <"$d/simgrid" >"$d/pred"
