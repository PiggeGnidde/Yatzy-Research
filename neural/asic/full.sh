set -eu
read -r tag f w args < <(tail -1 winner.txt)
test "$tag" = winner
${VERILATOR:-verilator} --cc --exe --build -j 3 -Wno-fatal --top-module chip --Mdir finalist -CFLAGS '-ffp-contract=off' chip.sv verify.cpp >finalbuild 2>&1
for i in {0..7};do
 ./finalist/Vchip $f $w 128 $((128*i)) >part$i 2>&1 &
done
wait
cat part[0-7]
test "$(grep -l 'chip PASS 128' part[0-7] |wc -l)" = 8
