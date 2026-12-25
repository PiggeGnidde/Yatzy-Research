set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
for tool in game samples pairs eval exact;do bash build "$tool";done
./game
./samples
./pairs >raw.dat
bash train.sh
bash more.sh
bash grow.sh
bash polish.sh
bash first.sh
bash iterate.sh
for x in w[136]*-* z[36]*-[12] s[36]*-2 g[36]*-[018] g[36]*-16;do bash map.sh "$x";done
./eval 3500 590000 w[136]*-* z[36]*-[12] s[36]*-2 >select
./eval 3500 590000 g[36]*-[018] g[36]*-16 >selectG
./eval 3500 590000 g[36]*-*p z[36]*-*p >selectP
./eval 3500 590000 g[36]*-*pf z[36]*-*pf >selectF
./eval 3500 590000 g64-16pfr g64-8pfr z64-2pr >selectR
./eval 20000 27000000 g64-16pf >holdout
./exact 1e-8 g64-8pf z32-2pf w64-1 z64-2p >front.ev
./exact 1e-9 g64-16pf >winner.ev
./exact 1e-9 g64-16pfr >repeat.ev
bash test.sh w16-0 12
bash test.sh z64-2 16
bash test.sh g64-16 8
bash test.sh g64-16pf 16
bash test.sh g64-16pfr 12
bash control.sh
./eval 3500 590000 g64-0pfr >selectC
./exact 1e-10 g64-16pfr >tight.ev
./eval 20000 27000000 g64-16pfr >winner_mc
python rank.py
