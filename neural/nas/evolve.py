import os,random,subprocess,concurrent.futures as cf,math,csv
R=random.Random(241226)
os.environ['OMP_NUM_THREADS']='1'
os.makedirs('runs',exist_ok=True)
db=[]
seen=set()
def calc(g):
 f,t,h,k,p,q,s=g
 bits=t*h*p+k*h*q+k*4
 return 11+(bits+7)//8,t*h+(h+1)*k
def fit(item):
 g,num,gen,parents=item
 size,mac=calc(g)
 f,*arch=g
 name='runs/v%03d'%num
 cmd=['./run'+f,3000,name,11001+num,'seed'+f,*arch,12,800,7000000]
 y=subprocess.check_output(list(map(str,cmd))).decode().split()
 mask=set(map(int,open(name+'.mask').readline().split()))
 return (g,float(y[2]),size,mac,num,gen,parents,float(y[3]),mac*38-37*len(mask&set(range(15)))*g[2])
def pick():
 b=R.choice([385,425,465,499,499,499,499,560,680,820,1100,1500])
 a=R.choice([0,.0002,.0007])
 pool=sorted(db,key=lambda x:-x[1]+max(0,x[2]-b)*.007+x[3]*a)
 return R.choice(pool[:min(5,len(pool))])
def breed(i):
 for _ in range(500):
  if i==0 or R.random()<.14:
   f=R.choice('ABCCCD');m=22 if f=='D' else 16
   g=[f,R.randint(39,64),R.randint(12,m),R.randint(9,m),R.choice([3,4,4,4]),R.choice([3,4,4,4]),R.randrange(3)]
   ids='-'
  else:
   x,y=pick(),pick();ids=str(x[4])+'+'+str(y[4])
   g=[u if R.random()<.65 else v for u,v in zip(x[0],y[0])]
   if R.random()<.2:g[0]=R.choice('ABCCD')
   for j in range(R.randint(1,3)):
    k=R.randrange(1,7)
    if k<=3:g[k]+=R.choice([-1,1])*R.randint(1,6 if k==1 else 3)
    elif k<=5:g[k]=7-g[k]
    else:g[k]=R.randrange(3)
  g[1]=max(30,min(64,g[1]))
  for k in (2,3):g[k]=max(7,min(28 if g[0]=='D' else 16,g[k]))
  g=tuple(g);size,_=calc(g)
  if g not in seen and 280<=size<=(499 if len(seen)%3 else 1600):
   seen.add(g);return g,len(seen),i,ids
 raise RuntimeError()
with cf.ThreadPoolExecutor(8) as pool,open('population.csv','w') as fp:
 out=csv.writer(fp);out.writerow('family inputs hidden1 hidden2 bits1 bits2 grid EV bytes MAC id generation parents SE cached_MAC38'.split())
 for gen in range(7):
  items=[breed(gen) for i in range(16)]
  for rec in pool.map(fit,items):
   db.append(rec);out.writerow([*rec[0],*rec[1:]]);fp.flush()
  print(gen,max(x[1] for x in db if x[2]<500),max(x[1] for x in db),flush=True)
