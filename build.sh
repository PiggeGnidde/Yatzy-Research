#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -std=c++17 -O3 -march=native -fopenmp app/solve.cpp -o "$tmp/solve"
(cd app && "$tmp/solve")
python3 - <<'PY'
import struct
from pathlib import Path
v=Path('app/dist/client/values.bin').read_bytes()
assert len(v)==16777216 and abs(struct.unpack_from('<d',v,32767*512)[0]-248.43998937786)<1e-8
PY
for d in wp13 wp20 genie gen; do cp app/dist/client/values.bin "$d/values.bin"; done
(cd wp20 && python3 build.py)
