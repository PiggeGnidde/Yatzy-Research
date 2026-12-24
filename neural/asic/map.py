from pyosys import libyosys as ys
import sys
d=ys.Design()
ys.run_pass('read_verilog -sv '+sys.argv[1]+'; synth -top '+sys.argv[2]+' -noabc; dffunmap; abc -g NAND -script +strash;dc2;map; clean; check -assert; stat',d)
