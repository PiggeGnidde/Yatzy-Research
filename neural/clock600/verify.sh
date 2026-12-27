set -eu
d=d$1;shift
(cd "$d"; ${VERILATOR:-verilator-cli} --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir obj chip.sv ../verify.cpp >build.log 2>&1)
"$d"/obj/Vchip "$@" >"$d/test.log"

