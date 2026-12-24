set -eu
cd "$1"
${VERILATOR:-verilator} --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir obj -CFLAGS '-ffp-contract=off' chip.sv ../verify.cpp >build.log 2>&1
cp ../b6.bin .
for i in 0 1 2 3;do
 ./obj/Vchip "$3" "$(($3+7))" "$5" $((i*256)) ../"$2" "$4" >part$i 2>&1 &
done
wait
cat part[0-3]
test "$(grep -l 'chip PASS' part[0-3] |wc -l)" = 4
