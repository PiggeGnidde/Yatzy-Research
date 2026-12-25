set -eu
export OPENBLAS_NUM_THREADS=1
for n in 6000 16000 60000;do (python learn.py $n h;python learn.py $n r;./mutate $n ${n}8 30000 0.6 >log$n;OMP_NUM_THREADS=1 ./eval 7000 1 ${n}83 >screen$n)&done
wait
