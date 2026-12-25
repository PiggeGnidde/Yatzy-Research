set -eu
f=$1
shift
OMP_NUM_THREADS=${OMP_NUM_THREADS:-3} ./newcheck "$@" >$f.ev 2>$f.progress
