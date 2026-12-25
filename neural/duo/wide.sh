set -eu
for i in base a4 c16 c64;do echo "$(cat $i) $(cut -d' ' -f2- extra$i)" >w$i;done
OMP_NUM_THREADS=3 ./teval 3500 590000 wbase wa4 wc16 wc64 >wide.screen
