set -eu
python grow.py
export DATA=more.dat
for h in 32 64;do
 g++ -DWIDTH=$h -std=c++17 -O3 -march=native -mprefer-vector-width=512 -ffast-math grow.cpp -o g$h
 for n in 0 8 16;do ./g$h 2 30000 .00007 321 g$h-$n z$h-2 $n .005 >logg$h-$n 2>&1 & done
done
wait
