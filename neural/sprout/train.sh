set -eu
for h in 16 32 64;do
 g++ -DWIDTH=$h -std=c++17 -O3 -march=native -mprefer-vector-width=512 -ffast-math learn.cpp -o l$h
 for e in 0 1;do ./l$h $e 45000 .00035 777 w$h-$e >log$h-$e 2>&1 & done
done
wait
