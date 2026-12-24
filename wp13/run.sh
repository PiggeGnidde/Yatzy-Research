set -e
g++ -ffast-math -O3 -march=native -fopenmp dp.cpp -o dp
OMP_NUM_THREADS=7 ./dp mean t300 t320 t340 x287 x300 x313 x322 x332 p1 p2 p4 p7 >results.csv
