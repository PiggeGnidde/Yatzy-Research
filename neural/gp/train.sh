set -e
bash build examples
bash build evolve
for spec in "zero pure 499" "r21 sm 499" "r28 tree 499" "b3 med 997" "b4 large 997" "e0 middle 995" "b6 top 1197";do set -- $spec; (./examples $1.bin $1.dat 24000 && ./evolve $1 $2.gp $3 212 2>$2.log) & done; wait
