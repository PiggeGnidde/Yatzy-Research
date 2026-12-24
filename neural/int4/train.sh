#!/bin/bash
set -eu
# Run in a working copy. Outputs replace the checkpoint files here.
bash build game && ./game
bash build samples && ./samples
export OMP_NUM_THREADS=9
bash build train && ./train 60000 m1 37
export OMP_WAIT_POLICY=PASSIVE
bash build lock && OMP_NUM_THREADS=4 ./lock 24000 locked 7 m1
bash build large && OMP_NUM_THREADS=6 ./large 48000 m2 32
bash build freeze && OMP_NUM_THREADS=5 ./freeze 32000 frozen 71 m2
bash build trim && OMP_NUM_THREADS=4 ./trim 36000 p1600 71 m2 1600
bash build shrink
OMP_NUM_THREADS=3 ./shrink 36000 n24 97 m2 24
OMP_NUM_THREADS=3 ./shrink 32000 n26 107 m2 26
python3 compact.py
python3 compact26.py
python3 pack4.py locked frozen p1600 dense24 dense26
