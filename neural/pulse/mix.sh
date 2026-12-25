set -eu
cp h$1 h$3
for z in 0 1 2 3;do cp r$2_$z r$3_$z;done
bash map.sh $3
