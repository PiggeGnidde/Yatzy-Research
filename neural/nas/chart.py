from validate import read
import csv,json,sys
def get(path):
 return list(csv.DictReader(open(path),delimiter='\t'))
exact={r['id']:float(r['EV']) for r in get('verified.tsv')}
hold={r['id']:r for r in get('holdout.tsv')}
points=[]
def add(i,arch,ev,size,mac,gen=-1,se=0,n=0):
 points.append(dict(id=i,arch=arch,ev=ev,loss=round(248.439989378-ev,10),bytes=size,mac=mac,gen=gen,se=se,n=n,exact=n==0))
for r in read():
 i=r['id'];gen=int(r['generation']) if r['generation'].isnumeric() else -1
 m=hold.get(i,r)
 name='{} · {}–{}–{}–1 · {}/{}/4 bit'.format(*[r[j] for j in ('family','inputs','hidden1','hidden2','bits1','bits2')])
 add(i,name,exact.get(i,float(m['EV'])),int(r['bytes']),int(r['cached_MAC38']),gen,0 if i in exact else float(m['SE']),0 if i in exact else int(m.get('N',800 if gen>=0 else 5000)))
for r in get('baseline.tsv'):
 add(r['id'],r['arch'],float(r['EV']),int(r['bytes']),int(r['mac']))
def pareto(data):
 return [d for d in data if not any((e['bytes']<=d['bytes'] and e['mac']<=d['mac'] and e['loss']<=d['loss']) and any(e[k]<d[k] for k in ('bytes','mac','loss')) for e in data)]
for name,rows in [('points',points),('pareto',pareto(points)),('verified-front',pareto([r for r in points if r['exact']]))]:
 with open(name+'.csv','w') as f:
  w=csv.DictWriter(f,fieldnames=points[0]);w.writeheader();w.writerows(sorted(rows,key=lambda x:x['bytes']))
open('Yatzy-Pareto.html','w').write(open('frontier.in').read().replace('DATASET',json.dumps(points,ensure_ascii=False)))
