set -e
for spec in '6 13' '7 13' '8 14' '10 18';do set -- $spec;OMP_NUM_THREADS=2 ./check $spec 1e-10 b6.bin >v$1 2>p$1 & done
wait
