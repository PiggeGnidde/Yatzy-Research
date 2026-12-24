from pyosys import libyosys as ys
import sys
d=ys.Design()
recipes=['strash;dc2;dch;map','strash;dc2;dc2;balance;rewrite;refactor;balance;map,-a','strash;dc2;&get,-n;&dch,-f;&nf,-a;&put','strash;dc2;map,-a','strash;dc2;dch,-f;map,-a']
idx=sys.argv[1]
script=recipes[int(idx)]
ys.run_pass('read_verilog -sv chip.sv; synth -top chip -noabc; dffunmap; abc -g NAND -script +'+script+'; clean; check -assert; stat; write_verilog -noattr -noexpr map'+idx+'.v',d)
