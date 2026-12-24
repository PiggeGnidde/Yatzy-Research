set -eu
bash build train
bash build naked
./naked >stats.dat
for j in 71 42 17;do ./train stats.dat 0 $j 48 >s$j.loop 2>log$j &done
wait
bash build sim
for j in 71 42 17;do OMP_NUM_THREADS=2 ./sim 1 4 0 0 4000 s$j.loop >res$j &done
wait
