from pathlib import Path
import re,sys
def rename(s):
 return re.sub(r'\b(encoder|mask|net|control|chip)\b',r'old_\1',s)
s=Path('chip.sv').read_text()
t=rename(Path('../original.sv').read_text())+s
t+="""
module pair(input clk,rst,start,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,
output [5:0] ca,cb,output [23:0] va,vb,output da,db);
old_chip refA(clk,rst,start,m,dice,upper,rolls,ca,va,da);
chip dutB(clk,rst,start,m,dice,upper,rolls,cb,vb,db);
endmodule
"""
Path('pair.sv').write_text(t)
