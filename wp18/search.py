import numpy as np,subprocess,random,sys,os
from scipy.optimize import linear_sum_assignment
a='abcdefghijklmno'
random.seed(18)
rng=np.random.default_rng(18)
def read(f):
 return {w[0]:list(map(float,w[1:])) for w in map(str.split,open(f)) if len(w)>1}
def engine(l,h):
 return subprocess.Popen(['./fast',str(l),str(h)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)
def score(p,S,f):
 if not S:return {}
 assert all(''.join(sorted(x))==a for x in S)
 print(*sorted(S),file=p.stdin,flush=True)
 d={}
 for line in p.stdout:
  if line.strip()=='end':break
  print(line.strip(),file=f,flush=True)
  x,*v=line.split();d[x]=list(map(float,v))
 assert len(d)==len(S)
 return d
def swap(x,i,j):
 y=list(x);y[i],y[j]=y[j],y[i];return ''.join(y)
def neighbors(x,n):
 return {swap(x,i,j) for j in range(n,15) for i in range(j)}
def fit(d):
 X=np.eye(15)[[[ord(c)-97 for c in x] for x in d]].reshape(-1,225)
 Y=np.array(list(d.values()))
 S={a,a[::-1],'o'+a[:-1]}
 for j in range(10):
  Z=X.reshape(-1,15,15).copy()
  Z[:,:j+2]=Z[:,:j+2].mean(1,keepdims=True)
  Z=Z.reshape(-1,225)
  y=Y[:,j]-Y[:,j].mean()
  b=np.linalg.solve(Z.T@Z+np.eye(225)*3,Z.T@y).reshape(15,15)
  for sign in [1,-1]:
   for w in [0,.08,.2]:
    S.add(''.join(a[i] for i in linear_sum_assignment(sign*b+rng.normal(size=b.shape)*w*b.std())[1]))
 return S
if __name__=='__main__':
 d=read('random.txt')
 p=engine(2,14)
 f=open('seed.txt','w')
 d.update(score(p,fit(d)-d.keys(),f))
 p.stdin.close()
 for n in [2,3,4,5,6,7,8,9]:
  q={x:y[n-2] for x,y in d.items()}
  p=engine(n,n);f=open('local%d.txt'%n,'w')
  for i in range(7):
   low=min(q,key=q.get);high=max(q,key=q.get)
   print(n,i,low,q[low],high,q[high],flush=True)
   S=(neighbors(low,n)|neighbors(high,n))-q.keys()
   if not S:break
   q.update({x:y[0] for x,y in score(p,S,f).items()})
  p.stdin.close()
