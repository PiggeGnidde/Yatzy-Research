set -eu
echo "$(cat base) $(cut -d' ' -f3- ja4)" >xbase
echo "$(cat a4) $(cut -d' ' -f3- jbase)" >xa4
OMP_NUM_THREADS=3 ./texact55 1e-8 xbase >cross1.ev &
OMP_NUM_THREADS=3 ./texact55 1e-8 xa4 >cross2.ev &
bash v55.sh jbase 6 &
wait
