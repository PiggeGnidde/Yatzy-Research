set -eu
python fast.py
python -c "from pyosys import libyosys as ys; ys.run_pass('read_verilog -sv chip.sv; synth_ice40 -top chip -json chip.json; stat',ys.Design())" >synth.log 2>&1
yowasp-nextpnr-ice40 --hx8k --package ct256 --json chip.json --freq 25 --timing-allow-fail --pcf-allow-unconstrained >route.log 2>&1
grep -E 'ICESTORM_LC:|Max frequency' route.log
