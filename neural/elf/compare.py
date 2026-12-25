from pathlib import Path
import numpy as np
d=np.memmap('options',mode='r',dtype='f').reshape(-1,66)
end=np.flatnonzero(d[:,65]<-9000)
out=np.memmap('matched',mode='w+',dtype='f',shape=(len(end),2,65))
start=0;rng=np.random.default_rng(855)
for i,e in enumerate(end):
 v=np.asarray(d[start:e,65]);j=v.argmax();w=np.exp((v-v[j])/3);w[j]=0
 k=np.searchsorted(np.cumsum(w),w.sum()*rng.random())
 out[i]=d[[start+j,start+k],:65]
 start=e+1
