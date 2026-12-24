import numpy as np
x=np.vstack([np.loadtxt('sim'+str(i),dtype=int) for i in range(10)])
b,g,z=x[:,:3].T;d=g-b
print(len(b),b.mean(),g.mean(),d.mean(),d.std()/.1e4, (d==0).mean(),np.percentile(d,[5,25,50,75,90,95,99,99.9]),(d>=50).sum())
for i in [b.argmin(),g.argmin(),d.argmax(),g.argmax()]:print(i,x[i])
for k in (0,1):
 a=z==k;print(k,a.sum(),b[a].mean(),g[a].mean(),d[a].mean())
for i in (100,150,200,250,300,330,375):
 a=(b<i)&(b>=({100:0,150:100,200:150,250:200,300:250,330:300,375:330}[i]));print(i,a.sum(),d[a].mean())
