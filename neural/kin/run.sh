set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=6
for x in game play screen;do bash build "$x";done
./game
if [ "${1:-}" = train ];then
 base64 -d ../rowjoint/net.b64 >net.bin
 bash build rows
 ./rows >train.bin
 for x in twin reuse variants;do python $x.py >$x.log;done
fi
export FIXED=1 DROP=3
for f in [tuv]?.txt;do
 case $f in t*) n=2400;; u*) n=4000;; v*) n=3200;;esac
 WEIGHTS=$f ./screen $n >$f.ev
done
for f in t1 t2 r32_16_8;do WEIGHTS=$f.txt ./play 1e-9 11 16 5 8 20 >$f.dp;done
WEIGHTS=r32_16_8.txt ./play 1e-10 11 16 5 8 20 >strict.dp
for job in 'a split 0' 'b flip 0' 'c rec 10' 'd mix 10' 'e same 10' 'f split 10';do bash map.sh $job;done
bash sweep.sh
python decode.py >decode.log
python area.py >area.txt
python audit_serial.py >audit.log
for f in x10 z10;do bash validate.sh $f;done
