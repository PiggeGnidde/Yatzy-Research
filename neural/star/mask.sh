set -eu
mkdir -p mask$1
sed -n '/^module mask/,/^endmodule/p' d$1/chip.sv >mask$1/mask.sv
(cd mask$1;verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module mask --Mdir ob mask.sv ../mask.cpp >build.log 2>&1)
mask$1/ob/Vmask $2 >d$1/weights.log
