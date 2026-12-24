from search import *
for n in [3,2,4,5]:
 d=read(f'local{n}.txt')
 p=engine(n,n);f=open(f'refine{n}.txt','w')
 S=set()
 for j in range(2,7):
  t=read(f'local{j}.txt')
  S.update([min(t,key=t.get),max(t,key=t.get)])
 for i in range(8):
  d.update(score(p,S-d.keys(),f))
  l=min(d,key=d.get);h=max(d,key=d.get)
  print(n,i,l,d[l],h,d[h],flush=True)
  S=(neighbors(l,n)|neighbors(h,n))-d.keys()
  if not S:break
 p.stdin.close()
