set -eu
cp h$1 h$3
for i in 0 1 2 3;do cp r$2_$i r$3_$i;done
OMP_NUM_THREADS=1 ./eval 6000 1 $3 >screen$3
bash map.sh $3 >map$3
