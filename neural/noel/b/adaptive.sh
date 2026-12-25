set -eu
bash build learnstop
./learnstop 4200839 >stop.dat
g++ -DADAPT -std=c++17 -O3 -march=native -ffp-contract=off -fopenmp eval.cpp -o adaptive
OMP_NUM_THREADS=2 ./adaptive 15000 5 4200839 >adaptive.log
bash map.sh 4200839x5e >map5e
CXXFLAGS=-DADAPT bash test.sh 4200839x5e 5
