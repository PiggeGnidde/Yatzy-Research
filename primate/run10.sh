#!/usr/bin/env bash
# Usage: bash run10.sh cards folds new-output-directory
set -euo pipefail
umask 077
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-8} OPENBLAS_NUM_THREADS=1
d=$3
mkdir -- "$d"
cp -- "$1" "$d/cards"
cp -- "$2" "$d/folds"
python3 grid10.py >"$d/g"
for y in 200 100 300;do
    export YATZY_CACHE="$d/p$y"
    ./tables9 "$y" "$d/t$y"
    ./policies7 "$y" "$YATZY_CACHE"
    ./time10 "$d/cards" "$d/t$y" "$y" <"$d/g" >"$d/r$y"
    ./time10 "$d/cards" "$d/t$y" "$y" low <"$d/g" >"$d/low$y"
done
export YATZY_CACHE="$d/p200"
./time9 "$d/cards" "$d/t200" 200 .15 .006 <"$d/g" >"$d/reference"
python3 - "$d" <<'PY'
import numpy as np,sys
from pathlib import Path
d=Path(sys.argv[1])
np.testing.assert_allclose(np.loadtxt(d/'r200')[:,2::8],np.loadtxt(d/'reference'),atol=0,rtol=2e-6)
PY
python3 fit10.py "$d"
python3 predict10.py "$d"
