set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-7}
for f in bonus.h model.h raw.h both.h game.cpp teach.h build cec.py area.py g64-16pfr jbase b4 test.sh;do cp "../swift/$f" .;done
for f in rule.h first both bonus;do cp "../attack/$f" .;done
for f in first.extra both.extra bonus.extra;do cp "../prune/$f" .;done
cp ../prune/dbest/chip.sv start.sv
cp ../micro/dp0/chip.sv p0.sv
cp ../micro/{programs,policy.h} .
export OPENBLAS_NUM_THREADS=1
cp ../duel/rank.h .
cp ../rows/collect.cpp .
if [ "${1:-}" = train ];then
 for file in game collect learn3;do bash build "$file";done
 ./game
 ./collect >states
 ./learn3 >learned
 for n in 4 12 32 64;do head -n "$n" learned >f$n.lut;done
fi
bash build measure3
./measure3 0 1e-9 3:f4.lut 3:f12.lut 3:f32.lut 3:f64.lut 2:f32.lut 15:f32.lut >loop.ev
for n in 4 12 32 64;do
 GEN=reuse bash map.sh loop$n "$n"
 bash test.sh loop$n 0 13 16 5 f$n.lut
done
python area.py >area.txt
