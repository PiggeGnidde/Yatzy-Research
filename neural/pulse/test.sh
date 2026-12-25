set -eu
d=d$1
${VERILATOR:-verilator-cli} --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir "$d/obj" "$d/chip.sv" "$PWD/verify.cpp" >"$d/build.log" 2>&1
"$d/obj/Vchip" "$1" "$2" >"$d/test.log"
cat "$d/test.log"
