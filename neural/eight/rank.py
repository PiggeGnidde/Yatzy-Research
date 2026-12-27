from learn import *
rng=np.random.default_rng(411)
u,s,v=np.linalg.svd(base[0],full_matrices=False)
sel=rng.integers(len(X)-60000,size=4096)
xx=X[sel];yy=y[sel];ww=wt[sel]
for k in (8,12,16,19):
 def evalgene(g):
  ix=g.argsort()[-k:]
  a=np.rint(u[:,ix]*s[ix]*64).clip(-127,127).astype('f')
  b=np.rint(v[ix]*128).clip(-127,127).astype('f')
  p=np.rint((a@b)/128).clip(-127,127)/64
  score=np.average(abs(forward(xx,[p,*base[1:]])[2]-yy)*12,weights=ww)
  return float(score),p,a,b
 pop=[-np.arange(len(s),dtype=float)]+[rng.normal(size=32)*6-np.arange(32) for i in range(19)]
 for gen in range(18):
  elite=sorted(pop,key=lambda x:evalgene(x)[0])[:4]
  pop=elite+[np.where(rng.random(32)<.5,elite[i%4],elite[rng.integers(4)])+rng.normal(size=32)*1.4 for i in range(16)]
 score,p,a0,b0=evalgene(elite[0])
 print(k,84*k,score,flush=True)
 with open('rank%d.txt'%k,'w') as f:
  print(32,16,8,file=f)
  for q,m0 in zip([p,*base[1:]],[64,64,128]):np.savetxt(f,q*m0,fmt='%d')
 np.savetxt('rank%d.factors'%k,np.r_[a0.ravel(),b0.ravel()],fmt='%d')
