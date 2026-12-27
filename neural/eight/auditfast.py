from math import comb
from pathlib import Path
import numpy as np
exec(Path('bound.py').read_text())
for name in ['r32_16_8']:
 h,k,n,*w=map(int,Path(name+'.txt').read_text().split())
 a=h*52;b=a+h*k
 part=[np.reshape(w[:a],(52,h)),np.reshape(w[a:b],(h,k)),np.array(w[b:])[:,None]]
 # Within a product, sign-magnitude partial sums are monotone.
 bounds=[int(np.max(np.abs(m).sum(axis=0)))*amp+128 for m,amp in zip(part,[1008,4095,4095])]
 assert max(bounds)<2**23,bounds
 assert max(map(abs,w))<128 and bounds[1]<2**22
 t=8*32*(22+11*7)+32*16*7+16*9
 c0=15*(t+3)
 c1=front+extra+1682*15*(t+2)+c0
 c2=front+extra+960*(keep-31+write-15)+c0
 assert max(c2,c1,c0)<10**9
 print(name,'limits',bounds,'clocks',c2,c1,c0)
