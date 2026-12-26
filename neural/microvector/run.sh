set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=6
for x in game eval drift;do bash build "$x";done
./game
if [ "${1:-}" = train ];then
 bash build samples
 ./samples >pairs
 python evolve.py >train.log
 bash build hard
 ./hard >hard.bin
 python tune.py >tune.log
 python controls.py >controls.log
fi
sed '1s/16 4 /16 7000 /' best2.net >marathon.net
sed '1s/16 4 /16 7000 /' tune1.net >long.net
python bound.py >bound.log
./eval 2000 890000 child1 fixed loop best{0..3} >screen.ev
./eval 6000 7492000 child1 fixed loop best2 best2:3 best2:7 marathon >final.ev
./eval 2000 890000 tune{0..5} >tune.ev
./eval 6000 11942000 child1 best2 tune1 tune1:3 tune1:7 long regular uniform flat >holdout.ev
./drift best2 >drift.log
./drift tune1 >tunedrift.log
for n in child1 best{0..3} fixed loop marathon tune{0..5} long regular uniform flat;do bash map.sh "$n";done
python area.py >area.txt
bash check.sh best2 best2 64
bash check.sh tune1 tune1 48
bash check.sh marathon marathon 1
head -63 regular.net|sed '1s/16 4 /16 3 /' >three.net
bash map.sh three
python area.py >area.txt
./eval 6000 11942000 three >three.ev
