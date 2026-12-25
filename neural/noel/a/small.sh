set -eu
export OPENBLAS_NUM_THREADS=1
for n in 1800 2400 3200 4100;do (
 python learn.py $n h;python learn.py $n r
 ./mutate $n ${n}8 30000 0.6 >log$n
 python compact.py ${n}83
 OMP_NUM_THREADS=1 ./eval 6000 1 ${n}839 >screen$n
 bash map.sh ${n}839 >map${n}83
)&done
wait
