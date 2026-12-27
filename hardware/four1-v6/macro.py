from pathlib import Path
import sys
from pyosys import libyosys as ys
p=Path('plus.sv').read_text().replace('reg [15:0] v[0:511],q;', 'wire [15:0] q;').replace('q<=v[readaddr];','').replace('if(write)v[dest]<=result;','')
p=p.replace(' always @(posedge clk)begin\n  hand<=',''' (* keep *) data512 mem(clk,readaddr,dest,write,result,q);
 always @(posedge clk)begin
  hand<=''')
p+='\n(* blackbox *) module data512(input clk,input [8:0] ra,wa,input we,input [15:0] wd,output [15:0] rd);endmodule\n'
assert 'data512 mem' in p
s=Path('terminal.sv').read_text()
if 'rom' in sys.argv:
 for name,w,a,addr,q in [('rom',8,12,'{tree,node}','q'),('hands',15,9,'j','hand'),('edges',9,11,'{j[7:0],f}','child'),('rom',8,13,'addr','data')]:
  import re
  t=s if q=='data' else p
  t=re.sub(r'reg \[\d+:0\] '+name+r'\[0:\d+\],'+q+';',f'wire [{w-1}:0] {q};',t)
  t=re.sub(r'\$readmemh\("[^"]+",'+name+r'\);','',t).replace('initial begin end','').replace('initial \n','\n')
  pos=t.index(q+'<='+name+'['+addr+'];')
  ins=t.rindex('always @(posedge clk)',0,pos)
  t=t[:ins]+f'(* keep *) macro_{q} read_{q}(clk,{addr},{q});\n '+t[ins:]
  t=t.replace(q+'<='+name+'['+addr+'];','')
  t+=f'\n(* blackbox *) module macro_{q}(input clk,input [{a-1}:0] ra,output [{w-1}:0] rd);endmodule\n'
  if q=='data':s=t
  else:p=t
f='ramrom.sv' if 'rom' in sys.argv else 'ram.sv'
Path(f).write_text(s+'\n'+p)
ys.run_pass('read_verilog -sv core.sv '+f+'; synth -flatten -top top -noabc; dffunmap; abc -g NAND -script +strash;dc2;dch,-f;map,-a; clean; check -assert; stat',ys.Design())
