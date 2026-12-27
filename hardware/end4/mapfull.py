import sys
from pyosys import libyosys as ys
ys.run_pass('read_verilog -sv '+sys.argv[1]+' end4.sv; synth -flatten -top top -noabc; dffunmap; abc -g NAND -script +strash;dc2;dch,-f;map,-a; clean; check -assert; stat',ys.Design())
