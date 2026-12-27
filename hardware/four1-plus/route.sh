set -eu
python -c "from pyosys import libyosys as ys;ys.run_pass('read_verilog -sv core.sv terminal.sv plus.sv; synth_ice40 -top top -json full.json; stat',ys.Design())" >synth.log 2>&1
yowasp-nextpnr-ice40 --hx8k --package ct256 --freq 25 --json full.json --pcf-allow-unconstrained --timing-allow-fail >route.log 2>&1
grep -E 'ICESTORM_(RAM|LC):|Max frequency' route.log
