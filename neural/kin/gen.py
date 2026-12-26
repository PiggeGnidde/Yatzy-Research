import sys,numpy as np,re
from pathlib import Path
name,scheme,order=sys.argv[1:4];d=Path('d'+name)
s=Path('origin/chip.sv').read_text()
H,K,N,*w=map(int,Path('r32_16_8.txt').read_text().split())
w=np.array(w);a=w[:1664].reshape(52,32);b=w[1664:2176].reshape(32,16);c=w[-16:]
rng=np.random.default_rng(int(order))
def perm(x):
 if order=='0':return np.arange(len(x))
 if int(order)<10:return rng.permutation(len(x))
 r=[int(rng.integers(len(x)))]
 while len(r)<len(x):
  opts=list(set(range(len(x)))-set(r))
  y=(x[opts]-x[r[-1]])**2
  r.append(opts[y.sum(1).argmin()])
 return np.array(r)
P=perm(a.T);Q=perm(b.T)
W=np.r_[a[:,P].T.ravel(),b[P][:,Q].T.ravel(),c[Q]]
assert np.array_equal(W[:1664].reshape(32,52)[np.argsort(P)].T,a)
assert np.array_equal(W[1664:2176].reshape(16,32)[np.argsort(Q)].T[np.argsort(P)],b)
(d/'order').write_text(str((P,Q)))
X=abs(W)+256*(W<0)
s=s.replace('wire [8:0] coef=rom[stream?BEND+dst:pc];','''wire [11:0] wa=stream?BEND+dst:pc;
wire [8:0] coef=rom[wa];''')
if scheme in ('flip','xf'):
 X^=(np.arange(len(W))%2)*256
 s=s.replace('neg=i==93?coef[8]',"neg=i==93?(coef[8]^wa[0])")
if scheme in ['rec','mix']:
 prev=0
 for t in range(len(X)):
  if t==1664:prev=0
  if t>=1664:break
  v=X[t];X[t]^=prev if scheme=='rec' else (prev>>1);prev=v
 s=s.replace('wire [8:0] coef=rom[wa];', '''reg [8:0] history;
wire [8:0] coef=rom[wa]^(pc<AEND?'''+('history' if scheme=='rec' else "{1'b0,history[8:1]}")+""":9'd0);
always @(posedge clk)begin
 if(i==83)history<=0;
 else if(i==93&&digit==7)history<=coef;
end""")
if scheme in ('split','x','xf','z'):
 s=s.replace('reg [8:0] rom[0:BEND+HEIGHT-1];','reg [8:0] rom[0:4095];').replace('wire [11:0] wa=stream?BEND+dst:pc;',"""wire [11:0] wa=stream?{8'hf0,dst[3:0]}:pc<AEND?{1'b0,dst[4:0],srcid}:{3'b100,dst[3:0],srcid[4:0]};""")
 Y=np.zeros(4096,dtype=int);Y[:2048].reshape(32,64)[:,:52]=X[:1664].reshape(32,52);Y[2048:2560]=X[1664:2176];Y[3840:3856]=X[2176:];X=Y
if scheme in ('x','xf','z'):
 s=s.replace('reg [11:0] pc;', 'reg layer;').replace('pc<=0;', 'layer<=0;').replace('pc<=pc+1;', 'if(!layer&&srcid==51&&dst==WIDTH-1)layer<=1;').replace('pc==AEND-1','dst==WIDTH-1').replace('pc<AEND','!layer').replace('pc>=AEND','layer')
 if scheme!='z':
  Y[:2048].reshape(32,64)[:,52:]=-1;Y[2560:3840]=-1;Y[3856:]=-1
(d/'weights.hex').write_text(''.join('xxx\n' if v<0 else f'{v:03x}\n' for v in X))
(d/'chip.sv').write_text(s)
