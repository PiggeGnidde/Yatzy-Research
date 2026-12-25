import os,random,subprocess,concurrent.futures as cf
r=random.Random(631)
def ev(arg):
 (x,y),n=arg
 a=subprocess.check_output(['./mnewsim','101212','2','4',str(n),'three'],env=dict(os.environ,KILLMASK='%x'%x,COARSE='%x'%y,OMP_NUM_THREADS='1')).decode().split()
 return float(a[2]),x,y,a[3]
def cost(x,y):
 return sum([1,2,3,4,18,20,30,44,48,57,58,61,62,63].count(i)*3+1 for i in range(64) if x>>i&1)+y.bit_count()*.4
with cf.ThreadPoolExecutor(4) as ex:
 pool=[(0,0)]+[(1<<i,0) for i in range(1,64) if i!=60]+[(0,1<<i) for i in [1,2,3,4,18,20,22,23,30,44,45,48,52,57,58,61,62,63]]
 for gen,n in enumerate([240,420,600,850,1200,3000]):
  res=[]
  for a,x,y,se in ex.map(ev,[(p,n) for p in pool]):
   print(gen,n,a,se,'%x'%x,'%x'%y,cost(x,y),flush=True);res.append((a,x,y))
  keep=sorted(res,key=lambda t:t[0]+.006*cost(*t[1:]),reverse=True)[:8]
  if gen==0:best=[(x,y) for a,x,y in res if a>247.38 and x+y]
  pool=[(x,y) for a,x,y in keep]
  while len(pool)<(22 if gen<4 else 8):
   x,y=r.choice(pool[:8]);u,v=r.choice(best);x^=u;y^=v
   if not x&y and (x,y) not in pool:pool.append((x,y))
