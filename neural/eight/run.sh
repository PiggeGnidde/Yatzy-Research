set -eu
mkdir -p work/dreplay
cp ../kin/*.{h,cpp,py,sh} ../kin/{b4,build,g64-16pfr,bonus,both,first,*.extra,programs,jbase,r32_16_8.txt} work/
cp ../replay/{mapnew.sh,policy.h} work/
cp ../replay/replay.dp work/
cp ../replay/dreplay/{chip.sv,weights.hex} work/dreplay/
cp *.h *.py *.sh *.txt work/
cd work
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=6
base64 -d ../../rowjoint/net.b64 >net.bin
for x in game play screen rows;do bash build "$x";done
./game
./rows >train.bin
if [ "${1:-}" = train ];then
 python learn.py >learn.log
 python paired.py >paired.log
 python rank.py >rank.log
fi
python diagnose.py >diagnose.log
for f in rank*.txt;do WEIGHTS=$f FIXED=1 DROP=3 REPLAY=1 ./screen 2500 >$f.ev;done
bash dp.sh book16 book32 book64
bash dp.sh control ignore pair
bash dp.sh thin16 thin32
bash synth.sh >synth.log
for f in thin16 thin32;do python rom.py $f;bash mapnew.sh $f;done
python fast.py
python auditrom.py >rom.log
bash mapnew.sh fast
python auditfast.py >limits.log
BINARY=1 WEIGHTS=r32_16_8.txt FIXED=1 DROP=3 ./play 1e-10 11 16 5 8 20 >fast.dp
BINARY=1 bash validate.sh fast
python area.py >area.txt
python results.py
