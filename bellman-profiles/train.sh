#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p dist
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-5}
for p in solve learning diagnostics guard; do
  g++ -std=c++17 -O3 -march=native -fopenmp "$p.cpp" -o "$p"
done
./solve
./learning
./diagnostics > diagnostic.csv
./guard > guard.csv
python3 check.py
