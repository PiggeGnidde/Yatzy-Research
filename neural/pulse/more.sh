set -eu
export OPENBLAS_NUM_THREADS=1
for n in 6400 8400 12000;do (python learn.py $n r) &done
for n in 3000 5000;do (python learn.py $n h) &done
wait
