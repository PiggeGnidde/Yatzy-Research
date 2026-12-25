set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-7}
for f in bonus.h model.h raw.h both.h game.cpp teach.h build cec.py area.py g64-16pfr jbase b4 test.sh;do cp "../swift/$f" .;done
for f in rule.h first both bonus;do cp "../attack/$f" .;done
for f in first.extra both.extra bonus.extra;do cp "../prune/$f" .;done
cp ../prune/dbest/chip.sv start.sv
cp ../micro/dp0/chip.sv p0.sv
cp ../micro/{programs,policy.h} .
export OPENBLAS_NUM_THREADS=1
bash build inteval
if [ "${1:-}" = replay ];then
 ./inteval 0 1e-9 base i96b8 i128b8 i128b7 '~2i128b8' @4,2,1
 exit
fi
for p in game collect eval distill compare;do bash build "$p";done
./game
./collect >states
for h in 32 64 96 128;do
 n=24000
 if [ $h = 32 ];then n=16000;fi
 if [ $h = 64 ];then n=20000;fi
 python train.py $h $n >train$h.log
 if [ $h -ge 96 ];then for b in 6 7 8;do python pack.py $h $b;done;fi
done
python compress.py >compress.log
bash bench.sh
./distill
for p in -1 0;do ./compare $p 1e-9 base small wide tiny >hw$p.ev;done
./compare -1 1e-9 one??? >single.ev
./inteval 0 1e-9 oracle >oracle.ev
./inteval 1 1e-9 base i128b8 >p1.ev
./inteval 0 1e-9 i128b8 i128b7 i128b6 '~2i128b8' '~3i128b8' @3,0,0.5 @3,0,1 @4,0,1 @4,0,2 >int.ev
./inteval 0 1e-9 i96b8 i96b7 i96b6 '~2i96b8' '~3i96b8' @3,0,1 @4,0,2 >int96.ev
./inteval 0 1e-10 i96b7 @0,0,1 i96b8 '~2i96b8' @3,2,2 >tight.ev
for id in direct p0;do
 sizes="small wide"
 if [ "$id" = direct ];then sizes="$sizes one???";fi
 for size in $sizes;do
  bash map.sh ${id}_$size $id $size
  bash test.sh ${id}_$size 0 20 16 5 $size
 done
done
python area.py >area.txt
