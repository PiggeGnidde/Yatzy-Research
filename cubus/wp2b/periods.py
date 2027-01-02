"""Evolve from zero separately for each fixed throw cadence. Test phase extrapolation."""
import numpy as np,subprocess,csv,io,tempfile
from pathlib import Path
_,t,m=np.fromfile('../wp1/events',np.uint8).reshape(-1,3).T
s=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
end=np.flatnonzero(t==2)[19999]+1
sp=np.diff(s[:np.searchsorted(s,end)+1])
assert sp.max()==3
def alarms(row,n):
 state=[0]*7
 genes=row[8:].astype(int).tolist()
 for j in range(n):
  v=state.copy()
  for i in range(0,72,3):
   a,b,table=genes[i:i+3]
   v.append((table>>(v[a]+2*v[b]))&1)
  state=[v[k] for k in genes[72:79]]
  yield row[4+v[genes[79]]+2*v[genes[80]]]
with tempfile.TemporaryDirectory() as td, open('periods.csv','w') as f:
 exe=Path(td)/'evolve'
 subprocess.run(['g++','-std=c++17','-O3','evolve.cpp','-o',exe],check=True)
 w=csv.writer(f,lineterminator='\n')
 w.writerow(['spacing','runs','exact_3','exact_30','internal_period_equals_spacing'])
 for L in range(2,17):
  y=np.bincount(sp*L)[1:]
  n=y[::-1].cumsum()[::-1]
  data=''.join(f'{a} {b}\n' for a,b in zip(y,n))
  out=subprocess.check_output([exe,'zero'],input=data,text=True)
  result=[]
  for row in np.loadtxt(io.StringIO(out)):
   if row[1]!=350:continue
   hit=np.array(list(alarms(row,30*L)))>.01
   ok=hit==(np.arange(1,30*L+1)%L==0)
   result.append([ok[:3*L].all(),ok.all(),row[3]==L])
  w.writerow([L,len(result),*np.sum(result,axis=0)])
