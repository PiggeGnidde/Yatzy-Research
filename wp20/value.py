import numpy as np,itertools
D={}
for l in list(open('laws'))[2:]:
 i,*r=l.split();v=np.zeros(81)
 for a,b in zip(r[::2],r[1::2]):v[int(a)]+=float(b)
 assert abs(v.sum()-1)<1e-8
 D[int(i)]=v
Q=np.zeros((375,81));P=np.zeros(81);S=np.zeros(len(D))
idx={s:i for i,s in enumerate(D)}
for l in list(open('priors'))[2:]:
 a,b,c=l.split();Q[int(a)]+=float(c)*D[int(b)];S[idx[int(b)]]+=float(c)
P=Q.sum(0)
assert abs(P.sum()-1)<1e-8
H=np.zeros((50000,81))
A=[]
for l in open('final.txt'):
 a,b,c,p,*_=l.split();H[int(a)]+=float(p)*D[int(c)]
 A.append((int(a),idx[int(c)],float(p)))
assert np.allclose(H.sum(1),1)
hands=[h for i in range(6) for h in itertools.combinations_with_replacement(range(1,7),i)]
ix={h:i for i,h in enumerate(hands)}
child=[[ix[tuple(sorted(h+(j,)))] for j in range(1,7)] for h in hands[:210]]
def solve(law,d):
 v=(law.cumsum(1)-law*.5)[:,np.minimum(80,np.maximum(0,np.arange(31)+d))].T
 if d<0:v[:-d]=0
 out=[]
 for k in range(0,len(law),2048):
  f=np.empty((462,min(len(law)-k,2048)))
  f[210:]=v[[sum(h) for h in hands[210:]],k:k+2048]
  for r in range(3):
   for i in reversed(range(210)):
    a,b,c,e,g,h=child[i];f[i]=(f[a]+f[b]+f[c]+f[e]+f[g]+f[h])/6
   if r<2:
    for i,js in enumerate(child):
     for j in js:np.maximum(f[j],f[i],out=f[j])
  out.extend(f[0])
 return np.array(out)
for d in [-20,-10,-5,0,5,10]:
 u=solve(P[None,:],d)[0];q=solve(Q,d).sum();h=solve(H,d);s=solve(np.array(list(D.values())),d)@S
 f=solve(np.array(list(D.values())),d);opt=np.bincount([i for i,j,p in A],weights=[p*f[j] for i,j,p in A]);loss=opt-h;assert loss.min()>-1e-8;print(d,u,q,s-loss.mean(),s,loss.std()/len(h)**.5,flush=True)
