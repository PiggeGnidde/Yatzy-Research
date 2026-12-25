from rom import rom
from pathlib import Path
import subprocess,sys,random,re,concurrent.futures as cf
rng=random.Random(301)
def measure(g):
 code=''.join(map(str,g));p=Path('search')/code;p.mkdir(parents=True,exist_ok=True)
 (p/'rom.sv').write_text(rom(g))
 if not (p/'log').exists():
  with open(p/'log','w') as f:subprocess.run([sys.executable,'../../map.py'],cwd=p,stdout=f,stderr=f,check=True)
 log=(p/'log').read_text().split('=== mask ===')[-1]
 v=sum(map(int,re.findall(r'(\d+)\s+\$_(?:NAND|NOT)_',log)))
 assert v>500
 return v,g
pool=[[0,0,0,0,0,1,3,2,6,7,5,4]]+[[rng.randrange(4),rng.randrange(2),rng.randrange(1,8),rng.randrange(2)]+rng.sample(range(8),8) for i in range(9)]
with cf.ThreadPoolExecutor(4) as ex:
 for it in range(6):
  results=sorted(ex.map(measure,pool))
  for v,g in results:print(it,v,''.join(map(str,g)),flush=True)
  pool=[g for _,g in results[:3]]
  while len(pool)<10:
   a=rng.choice(pool[:3]).copy()
   for _ in range(rng.randint(1,3)):
    i=rng.randrange(8)
    if i<4:a[i]=rng.randrange([4,2,8,2][i])
    else:
     i,j=rng.sample(range(4,12),2);a[i],a[j]=a[j],a[i]
   if a not in pool:pool.append(a)
