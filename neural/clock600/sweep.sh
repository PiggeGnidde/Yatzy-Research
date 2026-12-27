set -eu
export OMP_NUM_THREADS=2
for i in 2 3 4 5;do ./run 1e-9 11 2048 $i 12-26-12 >$i.ev 2>$i.progress & done;wait
