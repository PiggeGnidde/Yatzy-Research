set -eu
mkdir -p dist
export OMP_NUM_THREADS=7
for p in solve profiles; do g++ -std=c++17 -O3 -march=native -fopenmp "$p.cpp" -o "$p"; done
./solve
./profiles 20000 | tee rerun.txt
