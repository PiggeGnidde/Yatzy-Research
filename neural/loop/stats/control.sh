set -eu
sed -e 's/((y<<1>>k\&1)<<3)/0/' -e 's/((x<<1>>k\&1)<<3)/0/' train.cpp >open.cpp
bash build open
for j in 17 42 71;do
(./open stats.dat 0 $j 48 >o$j.loop 2>olog$j
head -46 o$j.loop >o$j.46;head -46 s$j.loop >s$j.46
OMP_NUM_THREADS=1 ./sim 0 4 0 0 7500 s$j.46 o$j.46 >off$j
OMP_NUM_THREADS=1 ./sim 1 4 0 0 7500 s$j.46 >on$j)&done
wait
