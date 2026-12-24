set -eu
for i in 1 2 3;do OMP_NUM_THREADS=1 ./fast 1 $i 0 0 1e-8 r128.loop >tick$i.ev 2>tick$i.prog &done
OMP_NUM_THREADS=1 ./fast 0 4 0 0 1e-8 r128.loop >cut.ev 2>cut.prog &
wait
