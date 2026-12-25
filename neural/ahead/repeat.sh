set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
python narrow.py
python top.py
for a in exact top qexact ceiling ceilalt shortlist game;do bash build "$a";done
./game
./exact 1e-9 3 5 jbase ja4 >full.ev
./exact 1e-9 1 5 jbase >second.ev
for x in 1 2 3 4;do ./exact 1e-8 1 $x jbase >limit$x.ev;done
for x in 2 3 5;do ./top 1e-8 1 $x jbase >top$x.ev;done
./shortlist 8000 jbase >shortlist.log
for w in 10 11;do WIDTH=$w ./qexact 1e-9 1 5 jbase >q$w.ev;done
./ceiling jbase 11 >ceiling.log
./ceilalt ja4 0 >alt.log
for w in 10 13 16;do bash map.sh $w $w;done
for w in 9 11;do for p in r l;do bash map.sh $p$w $w $p;done;done
for w in 10 11 12;do bash map.sh c$w $w c;done
bash map.sh fast 11 c cache
bash test.sh fast 11
dfast/obj/Vchip jbase 24 11 >dfast/test.log
python check.py
bash quick.sh
bash test.sh c11 11
dc11/obj/Vchip jbase 1 11 14 >dc11/ytest
python report.py
python rounds.py
python family.py
for a in rounds family;do bash build "$a";done
WIDTH=11 ./rounds 1e-10 1 5 jbase >rounds.log
./family jbase 11 >family.log
bash subsets.sh
bash pairs.sh
python report.py
