set -eu
for j in 7 10 11 12;do OMP_NUM_THREADS=1 ./beyond 1 $j 0 0 1e-8 r128.loop >tick$j.ev 2>tick$j.prog &done
for t in s o;do
 f=1;if [ $t = o ];then f=0;fi
 OMP_NUM_THREADS=2 ./fast $f 4 0 0 1e-9 ${t}{17,42,71}.after >$t.ev 2>$t.prog &
done
wait
