set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
for x in game samples more fit diagnose;do bash build "$x";done
./game
./samples
./more >more.dat
bash train.sh
for a in [abc][0-9] [abc][16][64];do bash map.sh "$a";done
for a in a4 c16 a16 c64 c4;do bash small.sh "$a";done
python wide.py
bash build wide
for a in base a4 c16 c64;do
 ./fit "$a" 6000 >cal$a
 ./wide "$a" 6000 >extra$a
done
bash wide.sh
python calibrated.py
for a in base kbase ka4 kc16 kc64;do bash final.sh "$a";done
./teval 3500 590000 kbase ka4 kc16 kc64 >cal.screen
./texact 1e-9 a4 c16 c64 >duo.ev
./texact 1e-9 kbase ka4 >cal.ev
./texact 1e-9 kc16 kc64 >other.ev
bash testt.sh ka4 6
./diagnose 15000 ka4 base >diag
bash counts.sh
bash v45.sh qa4 10
./texact45 1e-9 qa4 qbase >counts.ev
g++ -DMANY -std=c++17 -O3 -march=native -fopenmp diagnose.cpp -o diag45
./diag45 15000 qa4 >diagq
bash both.sh
./texact55 1e-9 ja4 jbase >both.ev
./texact55 1e-10 jc16 >winner.ev
./diagnose55 15000 ja4 >diagj
./diagnose55 15000 jc16 >diagc
bash v55.sh ja4 10
bash v55.sh jc16 12
bash cross.sh
python results.py
