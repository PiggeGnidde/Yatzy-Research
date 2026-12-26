from pathlib import Path
import numpy as np,sys
m=int(sys.argv[1])
d=Path('d'+str(m));d.mkdir(exist_ok=True)
x=np.array(open('p0.txt').read().split()[3:],int)
assert x[2240]==0
r=np.zeros(4096,int)
r[:2048].reshape(32,64)[:,:52]=x[:1664].reshape(52,32).T
r[2048:2560]=x[1664:2176].reshape(32,16).T.ravel()
r[2560:3072]=x[2241:].reshape(32,16).T.ravel()
r[3072:3104]=x[1632:1664]+x[2208:2240]
r[3840:3872]=x[2176:2208]
assert max(abs(r))<=127
for u in [r[2048:2560],r[2560:3072]]:assert max(abs(u).reshape(16,32).sum(1))*4095+128<2**23
(d/'weights.hex').write_text(''.join(f'{v:03x}\n' for v in abs(r)+256*(r<0)))
s=Path('dz10/chip.sv').read_text()
s=s.replace('wire [11:0] wa=',f"""localparam [14:0] maskroute=15'd{m};
wire route=maskroute[row]&&!use_nn;
wire [11:0] wa=""").replace("8'hf0,dst[3:0]","7'b1111000,route,dst[3:0]").replace("3'b100,dst","2'b10,route,dst").replace("!layer?{1'b0,dst","!layer&&route&&srcid==51?{7'b1100000,dst[4:0]}:!layer?{1'b0,dst").replace("wr&&use_nn","wr&&(use_nn||route)").replace('stream?8:WEIGHT_BITS-1','stream?8:6')
(d/'chip.sv').write_text(s)
