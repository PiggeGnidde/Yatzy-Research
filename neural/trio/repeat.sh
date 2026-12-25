set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
bash build game
./game
python mutate.py
python substitute.py
for i in mnewsim mnewcheck smnewsim smnewcheck;do bash build "$i";done
python genes.py >genes.log
for a in 2 3 4 5 6 8;do for b in 0 1 2 3;do echo "$a $b $(AA=$a BB=$b ./smnewsim 101212 2 4 900 three)";done;done >sub.log
python feedback.py
python checkfeedback.py
for i in fb?;do (cd "$i";python ../weightmap.py >log);done
for i in 0 1 2 4 8;do mkdir -p fr$i;python foldrom.py 400000000000000 $i|sed -n '/^module mask/,/^endmodule/p' >fr$i/rom.sv;(cd fr$i;python ../weightmap.py >log);done
KILLMASK=400000000000000 COARSE=0 ./mnewcheck 101212 2 4 1e-9 three >cut58.ev
KILLMASK=0 COARSE=1100000000010 ./mnewcheck 101212 2 4 1e-9 three >round.ev
for b in 0 1;do
 AA=2 BB=$b ./smnewcheck 101212 2 4 1e-9 three >sub2$b.ev
 bash subrun.sh sub2$b 2 $b
 bash subtest.sh sub2$b 2 >sub2$b/test.log
done
for d in share{1..5} regen joint jointAll omit round;do
 read -r -a params <"$d/params"
 bash run.sh "$d" "${params[@]}"
done
for d in share5 joint;do bash test.sh "$d" 4 >"$d/test.log";done
bash test.sh round 2 >round/test.log
bash test.sh jointAll 1 >jointAll/test.log
python count.py
for b in 0 1;do
 AA=2 BB=$b ./smnewcheck 101212 2 4 1e-9 four >four$b.ev
 bash fourrun.sh four$b 2 $b
 bash fourtest.sh four$b 2 >four$b/test.log
done
python count.py
