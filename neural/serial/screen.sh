set -eu
for spec in '121212 0 0' '101212 0 0' '101111 0 0' '101011 0 0' '100911 0 0' '101010 0 0' '091212 0 0' '101212 1 0' '101212 2 0' '101212 3 0' '101212 4 0' '101212 0 1' '101212 0 2' '101212 0 4';do (
OMP_NUM_THREADS=1 ./newsim $spec 3500 blank v8 >"sim_${spec// /_}") &
if (( $(jobs -pr|wc -l)>=7 )); then wait;fi;done;wait
