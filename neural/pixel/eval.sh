set -eu
export WEIGHTS=$1 FIXED=1
./play 1e-9 11 16 5 8 20 >$1.dp 2>$1.progress
