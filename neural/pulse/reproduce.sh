set -eu
export OPENBLAS_NUM_THREADS=1
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
bash build game && ./game
if [ "${1:-}" = train ]; then
 bash build teach && ./teach >train.dat
 bash build mutate
 python learn.py 4200 h
 python learn.py 12000 r
 cp h4200 h491
 for z in 0 1 2 3;do cp r12000_$z r491_$z;done
 ./mutate 491 77 26000 0.65
fi
for p in eval opening exact;do bash build "$p";done
./opening 773 >opening.tsv
for b in 0 1 2 3;do ./eval 6000 $b 773;done
./exact 1e-10 773
bash build byturn && ./byturn 1e-11 773
bash map.sh 773
bash test.sh 773 10
