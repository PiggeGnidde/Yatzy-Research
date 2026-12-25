set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-7}
for f in bonus.h model.h raw.h both.h game.cpp teach.h build cec.py area.py g64-16pfr jbase b4 test.sh;do cp "../swift/$f" .;done
for f in rule.h first both bonus;do cp "../attack/$f" .;done
for f in first.extra both.extra bonus.extra;do cp "../prune/$f" .;done
cp ../prune/dbest/chip.sv start.sv
cp ../micro/dp0/chip.sv p0.sv
cp ../micro/{programs,policy.h} .
export OPENBLAS_NUM_THREADS=1
cp ../rows/{collect.cpp,i96b8,i128b8} .
for f in game collect pairs limit trees rerank gate;do bash build "$f";done
./game
if [ "${1:-}" = train ];then
 ./collect >states
 ./pairs >pairs.bin
 python breed.py >breed.log
fi
./limit 0 1e-9 0 2 3 4 15 -2 -15 >limit.ev
./trees 0 1e-9 tree8 tree32 tree112 cart49_256 cart49_2048 cart55_256 cart55_2048 >trees.ev
./rerank 0 1e-9 2 3 4 15 102 103 104 115 >rerank.ev
./gate 0 1e-9 16 32 48 64 96 1008 1016 1024 1032 1048 1064 1096 >gate.ev
./gate 0 1e-9 128 160 192 256 320 384 1112 1128 1144 1160 1192 1256 >more.ev
for n in tree8 tree32 tree112;do
 GEN=logic bash map.sh "$n" "$n"
 bash test.sh "$n" 0 15 16 5 "$n"
done
python area.py >area.txt
