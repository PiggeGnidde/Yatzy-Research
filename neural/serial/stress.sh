set -eu
cd refine
for i in 0 1 2 3;do
 ./obj/Vchip 101212 1 32 $((1000+32*i)) ../one 2 4 >stress$i 2>&1 &
done
wait
cat stress[0-3]
test "$(grep -l 'chip PASS' stress[0-3]|wc -l)" = 4
