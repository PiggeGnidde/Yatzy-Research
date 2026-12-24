set -e
export OMP_NUM_THREADS=7
g++ -O3 -march=native -fopenmp sim.cpp -o sim
./sim 332 0 0 2000000 >mean.dat &
pid=$!
./sim 340 1 7916.41557 10000000 >t340.dat
./sim 320 1 561.80656 6000000 >t320.dat
./sim 300 1 200.11524 4000000 >t300.dat
wait $pid
