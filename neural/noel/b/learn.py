import numpy as np,sys
from sklearn.tree import DecisionTreeClassifier
d=np.fromfile('train.dat',np.uint16).reshape(-1,6).astype(int)
digits=np.arange(46656)[:,None]//(6**np.arange(6))%6
table=np.concatenate([digits[digits.sum(1)==n] for n in range(6)])
def base(d):
 m,r,j,k,u,row=d.T
 c=table[j]
 return [m>>i&1 for i in range(15)]+[r,k]+list(c.T)
def train(file,x,y,n):
 t=DecisionTreeClassifier(max_leaf_nodes=n,min_samples_leaf=15,random_state=42).fit(np.array(x,dtype='uint8').T,y)
 a=t.tree_
 with open(file,'w') as f:
  print(len(a.feature),file=f)
  for i,l in enumerate(a.children_left):print(a.feature[i],int(a.threshold[i]),l,a.children_right[i],t.classes_[a.value[i,0].argmax()],file=f)
n=int(sys.argv[1])
if sys.argv[2]=='h':
 b=d[d[:,3]>0][::2];m,r,j,k,u,row=b.T;c=table[j];h=table[u]
 a,i=np.where(c>0)
 x=[v[a] for v in base(b)]+[i,c[a,i],m[a]>>i&1]+[(h[a,l]>0)&((i<l)|(np.random.default_rng(42+l).random(len(a))<.55)) for l in range(6)]
 train('h'+str(n),x,np.where(h[a,i]==0,0,np.where(h[a,i]==c[a,i],2,1)),n)
else:
 b=d[d[:,5]!=15];m,r,j,k,u,row=b.T
 for z in range(3,-1,-1):
  prefix=row>>(z+1)<<(z+1)
  both=((m>>prefix)&((1<<(1<<z))-1)!=0)&((m>>(prefix+(1<<z)))&((1<<(1<<z))-1)!=0)
  x=base(b[both])+[prefix[both]>>i&1 for i in range(4)]
  train('r'+str(n)+'_'+str(z),x,row[both]>>z&1,n)
