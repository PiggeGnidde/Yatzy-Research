import numpy as np
x=np.loadtxt('audit.txt')
g,i,m,r,j,k,h,b,d,v=x.T
for a in [v>=1,v>=3,v>=5,i>=12,(i>=12)&(v>=1),k==0,(h>=420)&(h<456),(h>=456),(k==0)&(h==462),h==462,(h==462)&(v>=1),b==462,(i>=12)&(np.array([int(t%64).bit_count() for t in m])==1)]:
 print(a.sum(),v[a].sum()/20000)
for a in range(1,16):
 print(a,*[round(v[(i==a)&(k==y)].sum()/20000,4) for y in [2,1,0]])
for a in np.argsort(-v)[:10]:print(int(i[a]),[t for t in range(15) if int(m[a])>>t&1],int(r[a]),[int(d[a])>>3*t&7 for t in range(5)],int(h[a]),int(b[a]),v[a])
