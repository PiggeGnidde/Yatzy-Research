set -eu
export FIXED=1 DROP=3 OMP_NUM_THREADS=2
for m in 63 8192;do MASK=$m WEIGHTS=p0.txt ./play 1e-9 11 16 5 8 20 >p0.$m.dp 2>p0.$m.err & done
wait
