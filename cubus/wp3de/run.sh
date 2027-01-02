#!/bin/bash
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
sed '/^int main(){/,$d' ../wp1/cubus.cpp > "$work/wp1core.hpp"
g++ -I"$work"  -std=c++17 -march=native -O3 -fopenmp policies.cpp -o "$work/sim"
OMP_NUM_THREADS=3 "$work/sim" > "$work/data" 2>counts.txt
python3 test.py "$work/data"
