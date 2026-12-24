set -e
export OMP_NUM_THREADS=6
./sim 333 3 500 10000000 >x332.dat
./sim 323 3 100 7000000 >x322.dat
./sim 314 3 40 4000000 >x313.dat
./sim 301 3 16 3000000 >x300.dat
./sim 288 3 8 2000000 >x287.dat
