import numpy as np
x=np.loadtxt('train.csv',delimiter=',')
a,b=[x[np.arange(len(x))[:,None],2+((x[:,1].astype(int)^j))[:,None]+2*np.arange(15)] for j in [1,0]]
print(a[:,-1].mean(),b[:,-1].mean(),((a[:,-1]>b[:,-1])+.5*(a[:,-1]==b[:,-1])).mean())
d=np.diff(b,axis=1,prepend=0).astype(int)
print(np.unique(d))
for r in range(1,7):
 y=b[:,-1]-b[:,-1-r]
 z=d[:,:-r]
 bonus=np.any(z>50,axis=1)
 print(r,y.mean(),y.std(),bonus.mean(),[(round(y[t].mean(),2),round(y[t].std(),2)) for t in (bonus,~bonus)])
def emit(x):return '{'+','.join(str(round(float(i),3)) for i in x)+'},\n'
with open('model','w') as out:
 out.write('float model[12][33]={\n')
 for r in range(1,7):
  y=b[:,-1]-b[:,-1-r]
  z=d[:,:-r]
  for bonus in [False,True]:
   t=np.any(z>50,axis=1)==bonus
   q=z[t].copy()
   q[q>50]-=50
   q[q==50]=31
   X=np.array([np.bincount(row,minlength=32) for row in q])
   Y=y[t]
   def fit(X,Y):
    H=X-X.mean(0)
    w=np.linalg.solve(H.T@H+120*np.eye(32),H.T@(Y-Y.mean()))
    return w,Y.mean()-X.mean(0)@w
   w,c=fit(X[::2],Y[::2])
   print(r,bonus,Y.std().round(1),(Y[1::2]-X[1::2]@w-c).std().round(1))
   w,c=fit(X,Y)
   out.write(emit([c,*w]))
 out.write('};\nfloat last[2][81]={\n')
 z=d[:,:-1]
 for bonus in [False,True]:
  t=np.any(z>50,axis=1)==bonus
  p=np.bincount(d[t,-1],minlength=81)/sum(t)
  out.write(emit(p.cumsum()-.5*p))
 out.write('};\n')
