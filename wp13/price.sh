set -e
g++ -O3 -march=native -fopenmp sim.cpp -o priced
export OMP_NUM_THREADS=3
for r in 2 4 1 7; do ./priced 332 0 $r 1000000 >p$r.dat; done
