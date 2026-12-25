set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-7}
for f in bonus.h model.h raw.h both.h game.cpp teach.h build cec.py area.py g64-16pfr jbase base.sv b4 gen.py dp.cpp test.sh;do cp "../swift/$f" .;done
for f in check.cpp rule.h first both bonus;do cp "../attack/$f" .;done
for p in game rank edges dp screen;do bash build "$p";done
./game
./rank | LC_ALL=C sort -gk3 >rank.txt
./edges >edges.txt
python prune.py
bash train.sh
./screen 3500 12-12-12:gn 12-12-12:gl{1,3,6,12,24,48} 12-12-12:gr{12,24,48,80} 26-26-12 18-20-12 12-12-12 >screen.log
./dp 1e-9 11 0 36 26-26-12:g64-16pfr 12-12-12:gn >base.ev
./dp 1e-9 11 0 36 12-22-12:gl6 12-26-12:gr80 >aggr.ev
./dp 1e-9 11 0 36 12-20-12:g64-16pfr 18-20-12:gr48 >mid.ev
./dp 1e-9 11 0 36 12-26-12:g64-16pfr >best.ev
for f in variants leanlist tightlist;do
 case $f in variants) py=rom;;leanlist) py=lean;;tightlist) py=tight;;esac
 while read -r id spec;do GEN=$py bash map.sh "$id" "$spec";done <"$f"
done
python area.py >area.txt
bash test.sh plus 12-20-12:g64-16pfr 30 0
bash test.sh trim 12-22-12:gl6 18 0
./dp 1e-9 11 0 36 26-26-12:gr80 26-26-12:gl6 >all.ev
bash test.sh best 12-26-12:g64-16pfr 14 0
bash test.sh slim 12-26-12:gr80 14 0
python report.py >front.csv
bash test.sh all 26-26-12:gr80 14 0
