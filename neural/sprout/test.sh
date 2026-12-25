set -eu
cd d$1
${VERILATOR:-verilator-cli} --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir obj chip.sv ../verify.cpp >build.log 2>&1
./obj/Vchip ../$1 "$2" >test.log 2>&1
cat test.log
