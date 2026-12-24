set -eu
sed 's/readGP(argv\[3\]);/readGP(argv[3]);feedback=atoi(argv[4]);/' refresh.cpp >pairs2.cpp
bash build pairs2
for t in s o;do
 src=train
 if [ "$t" = o ];then src=open;fi
 sed -e "s/train.cpp/$src.cpp/" -e 's/"s42.dat"/argv[3]/' -e 's/j<92/j<80/' refit.cpp >fit$t.cpp
 bash build fit$t
done
for t in s o;do
 for j in 17 42 71;do
 (
 f=1;prog=train
 if [ "$t" = o ];then f=0;prog=open;fi
 b=$t$j
 head -40 $b.loop >$b.init
 ./pairs2 5 90000 $b.init $f >$b.pairs
 ./$prog $b.pairs 2 38 25 $b.init >$b.stage2 2>$b.log2
 cat $b.init $b.stage2 |head -50 >$b.before
 test "$(wc -l <$b.before)" = 50
 ./fit$t $b.before 128 $b.pairs >$b.after
 OMP_NUM_THREADS=1 ./sim $f 4 0 0 12000 $b.before $b.after >$b.score
 )&
 done
done
wait
