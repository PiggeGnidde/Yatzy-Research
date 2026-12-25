from pyosys import libyosys as ys
import sys
ys.run_pass('read_verilog -sv rom.sv; synth -top mask -noabc; dffunmap; abc -g NAND -script +strash;dc2;dch,-f;map,-a; clean; stat',ys.Design())
