set -eu
python check.py
cd d$1
${VERILATOR:-verilator-cli} --cc --exe --build -j 3 -Wno-fatal --top-module chip --Mdir obj chip.sv ../verify.cpp >build.log 2>&1
cd ..;d$1/obj/Vchip jbase 1 "$2" 3 >d$1/fulltest 2>&1
