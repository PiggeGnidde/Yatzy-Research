#!/bin/bash
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
sed 's/gen(428)/gen(20270102)/' ../wp1/cubus.cpp > "$work/new.cpp"
g++ -O3 -march=native -fopenmp "$work/new.cpp" -o "$work/new"
OMP_NUM_THREADS=3 "$work/new" > "$work/events"
python3 check.py "$work/events"
