set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-7}
for f in bonus.h model.h raw.h both.h game.cpp teach.h build cec.py area.py g64-16pfr jbase b4 test.sh;do cp "../swift/$f" .;done
for f in rule.h first both bonus;do cp "../attack/$f" .;done
for f in first.extra both.extra bonus.extra;do cp "../prune/$f" .;done
cp ../prune/dbest/chip.sv start.sv
cp ../shared/d8-5/chip.sv source.sv
for p in game data evolve oracle evaluate upper find;do bash build "$p";done
./game
./data 18500 >obs 2>data.log
./evolve <obs >programs 2>train.log
./find >cases.log
for m in 1 2;do ./oracle 1e-9 11 16 5 8 $m >o$m.ev;done
for m in 0 1 3;do
 ./evaluate 1e-9 11 16 5 8 $m >p$m.ev
 bash map.sh p$m $m
done
./upper 1e-9 11 16 5 8 1 >upper.ev
SKIP=1 ./evaluate 1e-9 11 16 5 8 1 >speed.ev
GEN=skip bash map.sh speed 1
GEN=skip bash map.sh fast direct
for n in 1 2 3;do GEN=slim bash map.sh s$n $n;done
python area.py >area.txt
bash test.sh p0 0 1 16 5 208 453 2 8
bash test.sh p1 1 1 16 5 148 453 2 8
bash test.sh p3 3 1 16 5 4114 453 2 8
dp0/obj/Vchip 0 1 16 5 512 341 1 8 >dp0/second.log
dp1/obj/Vchip 1 1 16 5 2 257 1 8 >dp1/second.log
dp3/obj/Vchip 3 1 16 5 6 325 1 8 >dp3/second.log
SKIP=1 bash test.sh speed 1 1 16 5 148 453 2 8
DIRECT=1 bash test.sh s2 0 15 16 5
python report.py >results.csv
