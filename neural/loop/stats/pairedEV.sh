set -eu
for t in s o;do
 f=1;if [ $t = o ];then f=0;fi
 OMP_NUM_THREADS=2 ./fast $f 4 0 0 1e-9 ${t}{17,42,71}.after >$t.ev 2>$t.prog &
done
wait
