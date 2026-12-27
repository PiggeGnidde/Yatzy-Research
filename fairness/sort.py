import sys,statistics,glob
def read():
 for f in glob.glob('*.out'):
  if f.startswith('b'):continue
  for line in open(f):
   row=list(map(float,line.split()))
   if len(row)!=22: continue
   b,t,y,l,g,e,p,*a=row
   yield tuple(map(int,row[:5])), [max(a),statistics.pstdev(a),sum(a)/100,statistics.mean(v*v for v in a)**.5, e,p*100],a
def show(r):
 k,m,a=r
 print(*k, '|',*map(lambda v:round(v,3),m),'|',*map(lambda v:round(v,2),[a[i] for i in [0,9,10,11,12,14]]))
if __name__=='__main__':
 d=list(read())
 for sub in [[r for r in d if r[0][3]==15],d]:
  for j in [0,1,2]:
   for r in sorted(sub,key=lambda x:x[1][j])[:2]:show(r)
