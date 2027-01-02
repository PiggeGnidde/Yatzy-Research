import numpy as np
rng=np.random.default_rng(42)
x,t,m=np.fromfile('events',np.uint8).reshape(-1,3).T
assert (t==2).sum()==30000 and (t>0).sum()==450000
s=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
f=x[s[:-1]]-1
assert (np.diff(s)<=3).all()
def collapse(dt):return np.add.reduceat(dt,s[:-1])
print('samples',len(f),np.bincount(f))
z=rng.lognormal(-.5*.45**2,.45,len(t))
real=collapse(z*np.choose(t,[2,5,20]))
for label,w,F in [('equal',collapse(np.full(len(t),2.)),f),('iid',collapse(z*2),f),('mixed',real,f),('shuffled',real,rng.permutation(f)),('noClock',real*0+2,f)]:
 print(label)
 print('mean',np.round([w[F==j].mean() for j in range(6)],3))
 print('P>3',np.round([(w[F==j]>3).mean() for j in range(6)],3))
 for n in [32,128,512,1024,4096]:
  B=len(F)//n
  a=F[:B*n].reshape(B,n)
  b=np.minimum(63,np.rint(4*w[:B*n])).astype(int).reshape(B,n)
  score=np.zeros((B,6),int)
  med=np.zeros(B,int)
  hits=base=cnt=0
  for i in range(n):
   d=np.sign(b[:,i]-med)
   if i>=n//2:
    guess=np.sign(score[np.arange(B),a[:,i]])
    hits+=np.sum((1+guess*d)/2)
    base+=np.sum((1+np.sign(score.sum(1))*d)/2)
    cnt+=B
   med+=d
   ix=np.arange(B),a[:,i]
   score[ix]=np.clip(score[ix]+d,-128,127)
   reset=np.max(abs(score),axis=1)>=127
   score[reset]=np.trunc(score[reset]/2)
  def win(v):return ((v>0)+.5*(v==0)).mean()
  top=score==score.max(1)[:,None]
  print(n,B,round(win(score[:,5]-score[:,0]),4),round((top[:,5]/top.sum(1)).mean(),4),round((np.diff(score,axis=1)>0).all(1).mean(),4),round(hits/cnt,4),round(base/cnt,4))

