set -eu
# Run in neural/replay, populating a fresh work directory with kin as base
root=$PWD
mkdir -p work
cp ../kin/*.{h,cpp,py,sh} ../kin/{b4,build,g64-16pfr,bonus,both,first,*.extra,programs,jbase,r32_16_8.txt} work/
cp -r ../kin/dz10 work/
cp *.h *.py *.sh p?.txt work/
cd work
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=6
for x in game play screen rows;do bash build "$x";done
./game
./rows >train.bin
if [ "${1:-}" = train ];then
 base64 -d "$root/../rowjoint/net.b64" >net.bin
 python partial.py >partial.log
fi
export FIXED=1 DROP=3
for f in p0 p1 p2 p3;do
 WEIGHTS=$f.txt ./screen 5000 >$f.txt.ev
 WEIGHTS=$f.txt ./play 1e-8 11 16 5 8 20 >$f.dp
done
for f in p2 p3;do WEIGHTS=$f.txt ./play 1e-9 11 16 5 8 20 >$f.tight.dp;done
bash mix.sh
bash route.sh
REPLAY=1 WEIGHTS=r32_16_8.txt ./play 1e-10 11 16 5 8 20 >replay.dp
python evolve.py >evo.log
python replay.py
python auditnew.py >auditnew.log
python cross.py >cross.log
for f in 63 8192;do python route.py $f;done
for f in evo replay 63 8192;do bash mapnew.sh $f;done
python area.py >area.txt
python report.py
REPLAY=1 bash validate.sh replay
bash routetest.sh 8192 8192 222
bash routetest.sh 63 8 218
