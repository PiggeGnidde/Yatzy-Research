set -eu
for spec in '5 12' '4 11' '6 12';do set -- $spec; OMP_NUM_THREADS=3 ./check $spec 1e-9 b6.bin >v$1-$2 2>p$1-$2 & done
wait
