set -eu
bash build evolve
bash build eval
for t in 4 10 24;do (./evolve $t 42 100000 >net$t 2>log$t;OMP_NUM_THREADS=1 ./eval 3000 1 net$t >res$t)&done
wait
