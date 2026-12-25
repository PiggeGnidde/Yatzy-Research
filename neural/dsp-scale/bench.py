from pyosys import libyosys as ys
import sys
n=int(sys.argv[1]);k=sys.argv[2]
op={'add':'assign y=a+b;', 'mul':'assign y=a*b;', 'mac':'always @(posedge clk)y<=y+a*b;', 'iq':'assign y=a*b-c*d;assign z=a*d+c*b;','fir':'assign y=a*b+c*d+e*f+g*h;'}[k]
open('bench.sv','w').write(f'module bench(input clk,input signed [{n-1}:0] a,b,c,d,e,f,g,h,output reg signed [{2*n+(k=="iq")+2*(k=="fir")-1}:0] y,z);{op}endmodule')
ys.run_pass('read_verilog -sv bench.sv; synth -top bench -noabc; dffunmap; abc -g NAND -script +strash;dc2;dch,-f;map,-a; clean; stat',ys.Design())
