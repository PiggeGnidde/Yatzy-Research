import sys
from pathlib import Path
src=Path('dmr32_16_8/chip.sv').read_text()
k=int(sys.argv[1]);bits=12-k
s=src.replace('reg [11:0] vec1[0:WIDTH-1],tmpact;', f'''reg [{bits}*WIDTH-1:0] ring;
reg [11:0] tmpact;
wire [11:0] fromring=ring[{bits-1}:0]<<{k};''')
s=s.replace('vec1[srcid]','fromring')
s=s.replace('wire signed [31:0] pred=',f'''wire [{bits-1}:0] packact=act>={4096-(1<<(k-1))}?{(1<<bits)-1}:(act+{1<<(k-1)})>>{k};
wire signed [31:0] pred=''')
s=s.replace('pc<=pc+1;',f'''pc<=pc+1;
 if(pc>=AEND||srcid==51)ring<={{pc<AEND?packact:ring[{bits-1}:0],ring[{bits}*WIDTH-1:{bits}]}};''').replace('vec1[dst]<=act;','')
print(s)
