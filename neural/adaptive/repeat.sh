set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-7}
for f in bonus.h model.h raw.h both.h game.cpp teach.h build cec.py area.py g64-16pfr jbase base.sv b4 gen.py dp.cpp test.sh samples.sv;do cp "../swift/$f" .;done
for f in rule.h first both bonus;do cp "../attack/$f" .;done
for f in rtl.py rom.py lean.py tight.py first.extra both.extra bonus.extra;do cp "../prune/$f" .;done
cp ../prune/dbest/chip.sv start.sv
python adddp.py
for p in game trial screen run cases demo;do bash build "$p";done
./game
./trial 3200 12-26-12 >screen.log
./screen 3200 12-26-12 >screen2.log
./demo >demo.log
for p in 8-5 16-5 8-36;do
 c=${p%-*};s=${p#*-}
 ./run 1e-9 11 "$c" "$s" 12-26-12 >"$p.ev"
 bash map.sh "$p" "$c" "$s"
 bash test.sh "$p" 12-26-12 1 "$c" "$s" 16384 217
 d"$p"/obj/Vchip 12-26-12 1 "$c" "$s" 23 444 >d"$p"/extra.log
done
d8-36/obj/Vchip 12-26-12 1 8 36 32767 295 >d8-36/open.log
bash map.sh safe 8 35
./run 1e-9 11 8 35 12-26-12 >safe.ev
bash test.sh safe 12-26-12 1 8 35 16384 217
for n in 20 24 26;do GEN=light bash map.sh light$n $n;done
for n in 20 26;do ./run 1e-9 11 0 -1 12-$n-12 >light$n.ev;done
bash test.sh light20 12-20-12 15 0 -1
python area.py >area.txt
python report.py >results.csv
