set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=4
cp ../ice/dfoldround/chip.sv gold.sv
cp ../serial/{C.h,raw.h,gp.h,packed.h,game.cpp,teach.h,build} .
cp ../trio/four .
python export.py
python gold.py >goldweights
bash build game
./game
if [ "${1:-}" = train ];then
 bash build dataset
 ./dataset >data
 bash build pairs
 ./pairs >options
 python compare.py
 for b in 7 8 9;do python train.py $b >train$b.log;python refine.py $b >ref$b.log;done
fi
bash build sim
GOLD=1 ./sim 12000 >baseline
./sim 12000 >scores
PAIRED=1 ./sim 12000 >scores2
for n in g7 g8 g9 p7 p8 p9 micro microwide swap microswap alu1 alu3 alu7 alu1tiny swapalu1tiny g7microalu3 g7microwidealu1tiny;do bash map.sh "$n";done
python area.py >area.txt
bash mask.sh g7 weights7
bash mask.sh p7 paired7
bash compare_enc.sh swap
bash check.sh g7 7 21 16
PAIRED=1 bash check.sh p7 7 21 16
bash check.sh micro 0 21 6
bash check.sh microwide 0 21 5
bash check.sh alu1 0 1 4
bash check.sh alu7 0 7 5
bash check.sh alu1tiny 0 1 4
bash check.sh g7microalu3 7 3 4
bash check.sh g7microwidealu1tiny 7 1 2
