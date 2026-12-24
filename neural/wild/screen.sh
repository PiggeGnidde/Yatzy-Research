set -eu
for j in 4 5; do
 for seed in 209 77;do
 for n in 2 6 12 24;do head -$n t$j-$seed >q$j-$seed-$n;done
 OMP_NUM_THREADS=2 ./sim $j $((j+7)) 8500 blank q$j-$seed-{2,6,12,24} >s$j-$seed &
 done
done
wait
