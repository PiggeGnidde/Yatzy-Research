set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=5
cp ../ice/dfoldround/chip.sv gold.sv
cp ../serial/{C.h,raw.h,gp.h,packed.h,game.cpp,teach.h,build} .
cp ../trio/four .
cp ../elf/{pairs.cpp,compare.py,gold.py,export.py} .
python gold.py >goldweights
python export.py
bash build game
./game
if [ "${1:-}" = train ];then
 bash build pairs
 ./pairs >options
 python compare.py
 python learn.py evo >evo.log
 for job in 'basic 0' 's64 64' 's96 96' 's160 160' 's384 384' 'e0 0' 'e96 96' 'e128 128' 'e144 144' 'e256 256' 'cut 128';do python learn.py $job >${job%% *}.log;done
fi
bash build sim
./sim 6000 basic s64 s160 s384 >scores
./sim 6000 e0 e96 e256 s96 >scores2
./sim 6000 e128 e144 cut >scores3
FRESH=1 ./sim 15000 e128 e256 e0 >fresh
for n in basic s64 s96 s160 s384 e0 e96 e128 e144 e256 cut;do
 bash map.sh $n
 bash mask.sh $n $n.w
done
bash map.sh cpu
python area.py >area.txt
bash validate.sh
bash check.sh cpu cpu 21 5
for n in e96 e128 e256 s96;do bash check.sh "$n" "$n" 21 16;done
