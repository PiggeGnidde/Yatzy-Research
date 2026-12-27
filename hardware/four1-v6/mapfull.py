import sys
from pyosys import libyosys as ys
ys.run_pass('read_verilog -sv core.sv terminal.sv plus.sv; synth -flatten -top top -noabc; dffunmap; abc -g NAND -script +strash;dc2;dch,-f;map,-a; clean; check -assert; stat',ys.Design())
