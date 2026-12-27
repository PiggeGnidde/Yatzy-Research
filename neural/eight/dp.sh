set -eu
export FIXED=1 DROP=3 REPLAY=1 OMP_NUM_THREADS=2
for f in "$@";do WEIGHTS=$f.txt ./play 1e-9 11 16 5 8 20 >$f.dp 2>$f.err & done;wait
