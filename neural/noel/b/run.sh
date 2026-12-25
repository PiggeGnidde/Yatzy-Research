set -eu
bash build mutate
bash build eval
for t in 2200 4200;do (
 ./mutate $t ${t}8 18000 0.7 >log$t
 for b in 1 2 3 5 16 1666;do OMP_NUM_THREADS=1 ./eval 4500 $b ${t}83 >>results$t;done
)&done
wait
