from pathlib import Path
import random,sys
weights=[(u>>k)&15 for u in Path('b6.bin').read_bytes()[11:] for k in (0,4)]
def rom(gen):
 layout,zero,flip,gray=gen[:4];order=gen[4:]
 # layer 2 reuses the vacant addresses of layer 1 (unit 21)
 s=['module mask(input [1:0] layer,input [4:0] unitid,outid,input [5:0] index,output reg [3:0] token);',
 "wire [4:0] row=layer==0?unitid:layer==1?outid:5'd21;",
 "wire [11:0] addr="+['{|layer,row,index}','{|layer,index,row}','{row,index,|layer}','{index,row,|layer}'][layout]+';','always @* begin case(addr)']
 for l,(base,h,n) in enumerate([(0,23,64),(1472,21,23),(1955,1,21)]):
  for o in range(h):
   for j in range(n):
    v=weights[base+j*h+o]
    r=21 if l==2 else o
    a=[(bool(l)<<11)+64*r+j,(bool(l)<<11)+32*j+r,128*r+2*j+bool(l),64*j+2*r+bool(l)][layout]
    val=order[v&7]
    sign=((v>>3)^(flip>>(v&7)&1))
    s.append(f"{a}:token=4'b"+('x' if not v and zero else str(sign))+f'{val:03b};')
 s.append("default:token="+("4'bxxxx" if gray else '0')+";endcase end\nendmodule")
 return '\n'.join(s)
if __name__=='__main__':print(rom(list(map(int,sys.argv[1]))))
