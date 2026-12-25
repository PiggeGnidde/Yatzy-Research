set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
(cd a
 bash build exact
 for t in 277 377 477 677 218;do
 case $t in 277) h=2400839;;377) h=3200839;;477) h=4100839;;677) h=6000839;;218) h=2400839;;esac
 r=7739
 if [ "$t" = 218 ];then r=1800839;fi
 cp h$h h$t
 for i in 0 1 2 3;do cp r${r}_$i r${t}_$i;done
 done
 ./exact 1e-10 5410083109 377 277
 bash map.sh 5410083109
 bash test.sh 5410083109 10)
for d in b c;do
 (cd $d;bash build game;./game;bash build eval)
done
(cd b
 bash build teach;./teach >train.dat
 bash build period;./period
 ./eval 15000 5 4200839
 bash mapall.sh
 bash adaptive.sh)
(cd c
 ./eval 3000 1 net4 net10 net24
 bash map.sh net24
 bash test.sh net24 24)
python report.py
