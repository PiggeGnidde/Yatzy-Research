set -eu
mkdir -p quick
cp dc11/chip.sv quick/
sed 's/k=z%3/k=2*(z%2)/' verify.cpp >quick.cpp
cd quick
${VERILATOR:-verilator-cli} --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir obj chip.sv ../quick.cpp >build.log 2>&1
cd ..
quick/obj/Vchip jbase 16 11 >dc11/direct.log
