set -eu
mkdir -p masks
sed -n '/^module mask/,/^endmodule/p' d$1/chip.sv >masks/mask.sv
(cd masks;verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module mask --Mdir ob mask.sv ../mask.cpp >build.log 2>&1)
masks/ob/Vmask $2 >d$1/weights.log
