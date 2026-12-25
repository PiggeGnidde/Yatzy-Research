set -eu
d=$1
read w1 w2 mode serial flags gp rom <plus1/config; read KILLMASK COARSE sh fb <"$d/params"; export KILLMASK COARSE
cd $d
${VERILATOR:-verilator-cli} --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir obj -CFLAGS '-ffp-contract=off' chip.sv ../mverify.cpp >build.log 2>&1
cp ../b6.bin .
for z in 0 1 2 3;do
 ./obj/Vchip $((100000+w1*100+w2)) $mode "$2" $((z*330)) ../"$gp" $((flags&512?2:0)) $((flags&16?4:0)) >part$z 2>&1 &
done
wait
cat part[0-3]
test "$(grep -l 'chip PASS' part[0-3]|wc -l)" = 4
