from pyosys import libyosys as ys
import sys,subprocess,pathlib,pyosys
d=ys.Design()
ys.run_pass('read_verilog -sv chip.sv; synth -flatten -top chip -noabc; dffunmap; design -save gold; abc -g NAND -script +strash;dc2;dch,-f;map,-a; clean; check -assert; stat; write_verilog -noattr -noexpr final.v; flatten; clean; write_blif final.blif; design -load gold; flatten; clean; write_blif gold.blif',d)
abc=pathlib.Path(pyosys.__file__).parent/'yosys-abc'
subprocess.run([str(abc),'-c','cec gold.blif final.blif'],check=True)

