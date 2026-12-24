from pyosys import libyosys as ys
import sys
d=ys.Design()
script='strash;dc2;map' if 'opt' in sys.argv else 'strash;map'
ys.run_pass('read_verilog -sv chip.sv; synth -top chip -noabc; dffunmap; abc -g NAND -script +'+script+'; clean; check -assert; stat; write_verilog -noattr -noexpr gates.v',d)
