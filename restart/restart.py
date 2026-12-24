import os,subprocess
os.environ['OMP_NUM_THREADS']='8'
def ev(g,m,r):
 x=float(subprocess.check_output(['./fixed',str(g),str(m),str(r)]).split()[3])
 print(g,m,r,x,flush=True)
 return x
def root(g,m,c,x,y):
 a,b=x;d,e=y
 for i in range(10):
  if abs(e-c)<0.00025:break
  t=d+(c-e)*(d-a)/(e-b)
  a,b,d,e=d,e,t,ev(g,m,t)
 print('root',g,m,c,d,e,flush=True)
 return d,e
for g in [340,320,300]:
 rows=[list(map(float,l.split()[:4])) for l in open('first') if l.startswith(str(g)+' 1 ')]
 p,q=[v[2:] for v in rows[:2]]
 root(g,1,0,p,q)
 root(g,1,2,p,q)
