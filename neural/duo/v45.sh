set -eu
cd dt$1
${VERILATOR:-verilator-cli} --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir obj chip.sv ../tverify45.cpp >build.log 2>&1
cd ..;dt$1/obj/Vchip $1 "$2" >dt$1/test.log 2>&1
cat dt$1/test.log
