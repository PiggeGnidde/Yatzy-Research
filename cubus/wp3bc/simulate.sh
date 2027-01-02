#!/bin/sh
set -eu
# Instrument the simulator before rolls replace the released dice slots.
sed '/for(int\&i:x)if(!i)i=dice(gen);/i\ putchar(!x[0]);putchar(count(x.begin()+1,x.end(),0));' ../wp1/cubus.cpp > simulator.local
g++ -x c++ -O3 -march=native -fopenmp simulator.local -o sim.local
OMP_NUM_THREADS=4 ./sim.local > motion.local
OPENBLAS_NUM_THREADS=1 python3 analyse.py
