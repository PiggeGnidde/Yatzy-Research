set -eu
bash build rtl
for f in "$@"; do
 ./rtl "$f" >scorer.sv
 ${VERILATOR:-verilator} --binary -j 3 -Wno-fatal --top-module tb scorer.sv tb.sv >"$f.build" 2>&1
 ./obj_dir/Vtb >"$f.test"
 ${YOSYS:-yosys} -p "read_verilog -sv scorer.sv; hierarchy -top scorer; proc; opt; stat" >"$f.stat"
done
