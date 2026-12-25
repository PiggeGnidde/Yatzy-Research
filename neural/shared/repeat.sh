set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
for f in bonus.h model.h raw.h both.h game.cpp teach.h build cec.py area.py g64-16pfr jbase base.sv b4 gen.py test.sh samples.sv;do cp "../swift/$f" .;done
for f in rule.h first both bonus;do cp "../attack/$f" .;done
for f in first.extra both.extra bonus.extra;do cp "../prune/$f" .;done
cp ../prune/dbest/chip.sv start.sv
cp ../adaptive/adaptive.py .
for p in game screen run probe find;do bash build "$p";done
./game
./screen 3200 12-26-12 >screen.log
./find >cases.log
./probe >probe.log
bash map.sh ref 8 5 0
for id in 4-5 8-5 4-36 4-216 8-216;do
 f=${id%-*};s=${id#*-};m=4114
 if [ "$f" = 8 ];then m=4176;fi
 if [ "$s" = 216 ];then GEN=bounded bash map.sh "$id" "$f";else bash map.sh "$id" "$f" "$s" 1;fi
 ./run 1e-9 11 16 "$s" "$f" 12-26-12 >"$id.ev"
 bash test.sh "$id" 12-26-12 1 16 "$s" "$m" 453 2 "$f"
done
d8-216/obj/Vchip 12-26-12 1 16 216 16384 223 1 8 >d8-216/extra.log
for n in 9 10;do
 a=$((8>>(11-n)));b=$((2*a))
 GEN=compact bash map.sh c$n $n
 ./run 1e-9 $n $b 5 $a 12-12-12 >c$n.ev
 bash test.sh c$n 12-12-12 1 $b 5 16384 217 1 $a $n
done
GEN=quick bash map.sh quick 0
./run 1e-9 11 8 216 0 12-26-12 >quick.ev
python area.py >area.txt
python report.py >results.csv
bash test.sh quick 12-26-12 1 8 216 16384 217 1 0
d8-216/obj/Vchip 12-26-12 1 16 216 2 318 1 8 >d8-216/four.log
