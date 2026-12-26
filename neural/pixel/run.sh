set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=6
for x in game play screen;do bash build "$x";done
./game
if [ "${1:-}" = train ];then
 base64 -d ../rowjoint/net.b64 >net.bin
 bash build rows
 ./rows >train.bin
 bash build symbol
 ./symbol <train.bin >expressions
 for job in distil refine prune;do python $job.py >$job.log;done
fi
for f in [srp]*_*.txt;do WEIGHTS=$f FIXED=1 ./screen 2200 >$f.ev;done
WEIGHTS=expressions SYM=1 FIXED=1 ./screen 2200 >symbol.ev
for f in r28*.txt r32*.txt;do WIDE=1 WEIGHTS=$f FIXED=1 ./screen 2200 >$f.wide;done
for f in r32_16_8.txt r36_16_8.txt;do for d in 2 3 4;do WEIGHTS=$f DROP=$d FIXED=1 ./screen 2200 >$f.d$d;done;done
for t in s48_24_7 s40_20_7 r36_16_8 r32_16_8 r28_14_8;do bash eval.sh $t.txt;done
for t in s48_24_7 s40_20_7 r36_16_8 r32_16_8;do bash synth.sh $t;done
bash trial.sh r32_16_8
for i in 2 3;do
 DROP=$i FIXED=1 WEIGHTS=r32_16_8.txt ./play 1e-9 11 16 5 8 20 >pack$i.dp
 bash ring.sh $i
 bash ringtest.sh $i
 bash fold.sh $i
 bash foldtest.sh $i
done
bash validate.sh
DROP=3 FIXED=1 WEIGHTS=r32_16_8.txt ./play 1e-10 11 16 5 8 20 >strict.dp
python audit_serial.py >audit.log
python area.py >area.txt
python report.py >results.csv
