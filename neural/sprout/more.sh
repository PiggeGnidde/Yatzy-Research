set -eu
bash build more; ./more >more.dat
export DATA=more.dat
for h in 32 64;do
 g++ -DWIDTH=$h -std=c++17 -O3 -march=native -mprefer-vector-width=512 -ffast-math learn.cpp -o l$h
 for e in 1 2;do ./l$h $e 115000 .00016 991 z$h-$e >logz$h-$e 2>&1 & done
 ./l$h 2 115000 .0012 991 s$h-2 >logs$h-2 2>&1 &
done
wait
