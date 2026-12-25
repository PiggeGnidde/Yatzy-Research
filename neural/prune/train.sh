set -eu
bash build collect
bash build evolve
OMP_NUM_THREADS=7 ./collect 16000 >data
for x in first both bonus;do OMP_NUM_THREADS=2 ./evolve $x <data >$x.extra 2>$x.log & done
wait
