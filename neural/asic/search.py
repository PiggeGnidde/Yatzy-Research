from pathlib import Path
import sys,random,re,subprocess,csv,concurrent.futures as cf
from net import net
from serial import generate
r=random.Random(2412)
out=Path('runs');out.mkdir(exist_ok=True)
def synth(item):
 name,src,top=item
 file=out/(name+'.sv')
 log=out/(name+'.log')
 if not file.exists() or file.read_text()!=src or not log.exists() or '6. Printing statistics.' not in log.read_text():
  file.write_text(src)
  with log.open('w') as f:subprocess.run([sys.executable,'map.py',str(file),top],stdout=f,stderr=f,check=True)
 data=log.read_text().split('6. Printing statistics.')[-1]
 counts=dict((k,int(v)) for v,k in re.findall(r'(\d+)\s+\$_(\w+)_',data))
 assert set(counts)<=set(['DFF_P','NAND','NOT']) and counts['NAND']>0,counts
 return tuple(counts.get(k,0) for k in ('NAND','NOT','DFF_P'))
def cost(c):return c[0]+c[1]+9*c[2]
def batch(items):return list(pool.map(synth,items))
p=[(6,13),(7,13),(8,14),(10,18)]
ev=[float(Path('v'+str(f)).read_text().split()[3]) for f,w in p]
space=[4,3,2,2,3,3]
def fresh():return tuple(r.randrange(n) for n in space)
def make(g):
 i,*a,e=g
 return net(*p[i],*a)
def key(g):return ''.join(map(str,g[:-1]))
def child(a,b):
 g=[r.choice(pair) for pair in zip(a,b)]
 for _ in range(r.randint(1,3)):
  j=r.randrange(len(g));g[j]=r.randrange(space[j])
 return tuple(g)
if __name__=='__main__':
 pool=cf.ThreadPoolExecutor(5)
 ctl,*enc=batch([('ctl',Path('control.sv').read_text(),'control')]+[(f'enc{i}',generate(i),'encoder') for i in range(3)])
 print(ctl,enc,flush=True)
 pop=[(3,0,0,0,0,0),(0,0,1,1,0,1),(1,1,0,1,1,2),(2,2,1,0,2,2)]+[fresh() for _ in range(6)]
 scores={}
 with open('search.csv','w') as file:
  w=csv.writer(file);w.writerow('gen genome frac width ev_lower encoder network control nand inv dff ge'.split())
  for it in range(5):
   items={key(g):make(g) for g in pop}
   nets=dict(zip(items,batch([(k,s,'net') for k,s in items.items()])))
   for g in pop:
    a=enc[g[-1]];b=nets[key(g)]
    c=tuple(sum(t) for t in zip(a,b,ctl))
    scores[g]=cost(c) if ev[g[0]]>=247.439989378 else float('inf')
    w.writerow([it,''.join(map(str,g)),*p[g[0]],ev[g[0]],cost(a),cost(b),cost(ctl),*c,cost(c)])
   file.flush()
   elite=sorted(scores,key=scores.get)[:5]
   print(it,elite[0],scores[elite[0]],flush=True)
   pop=[]
   while len(pop)<10:
    g=child(r.choice(elite),r.choice(elite)) if r.random()<.85 else fresh()
    if g not in scores and g not in pop:pop.append(g)
 winner=elite[0]
 Path('chip.sv').write_text(generate(winner[-1])+make(winner)+Path('control.sv').read_text())
 print('winner',*p[winner[0]],*winner[1:])
