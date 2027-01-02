"""Blind observations, a directional score learned from Bellman training data."""
import numpy as np,sys,csv
x,t,m=np.fromfile(sys.argv[1],np.uint8).reshape(-1,3).T
ix=np.r_[0,np.flatnonzero(t==2)[11999::12000]+1]
assert ix.size==6 and ix[-1]==len(t)
rng=np.random.default_rng(311)
worlds={}
for j,rate in enumerate([0,1,5,20,100]):
 seg=slice(ix[j],ix[j+1])
 k=t[seg]
 s=np.r_[0,np.flatnonzero((k>0)|(m[seg]>0))+1]
 f=x[seg][s[:-1]].astype(int)-1
 w=np.add.reduceat(rng.lognormal(-.45**2/2,.45,len(k))*np.choose(k,[2,5,20]),s[:-1])
 clock=np.minimum(63,np.rint(w*4)).astype(int)
 cuts=np.searchsorted(s,np.flatnonzero(k==2)[[2999,5999]]+1)
 worlds[str(rate)]=[np.column_stack((a,b)) for a,b in zip(np.split(f,cuts),np.split(clock,cuts))]
worlds['permuted']=[np.column_stack((rng.permutation(a[:,0]),a[:,1])) for a in worlds['0']]
worlds['same_law']=[a.copy() for a in worlds['0']]
worlds['slow_clock']=[np.column_stack((a[:,0],np.rint(a[:,1]*.8).astype(int))) for a in worlds['0']]
def model(z):
 a,b=z.T
 return np.sign(np.bincount(a,weights=b-b.mean(),minlength=6))
# Learn whether each anonymous face predicts longer or shorter waits.
direction=model(worlds['0'][0])
def scores(z,n):
 z=z[:len(z)//n*n].reshape(-1,n,2)
 y=z[:,:,1]; a=direction[z[:,:,0]]
 return -(a*(y-y.mean(axis=1,keepdims=True))).mean(axis=1)
with open('classification.csv','w') as fout:
 o=csv.writer(fout,lineterminator='\n')
 o.writerow(['N','alternative','n0','n1','threshold','specificity','sensitivity','balanced_accuracy','power_at_calibrated5pct','actual_fpr'])
 for n in (32,128,512,2048,8192):
  null=scores(worlds['0'][1],n)
  a=scores(worlds['0'][2],n)
  for label,data in worlds.items():
   if label=='0':continue
   b=scores(data[2],n)
   th=(null.mean()+scores(data[1],n).mean())/2
   p,q=(a<=th).mean(),(b>th).mean()
   hi=np.quantile(null,.95)
   o.writerow([n,label,len(a),len(b),*np.round([th,p,q,(p+q)/2,(b>hi).mean(),(a>hi).mean()],6)])
# A switch can occur at a boundary of 256-landing blocks. Scan 8 blocks on either side.
# Draw non-overlapping chunks in each actual stream, resample their scores with replacement.
def block(label,split):return scores(worlds[label][split],256)
def paths(label,split):
 def draw(k):return rng.choice(block(k,split),(5000,8))
 return np.column_stack((draw('0'),draw(label)))
def scan(v):
 return np.array([v[:,i:].mean(1)-v[:,:i].mean(1) for i in range(4,13)]).T
threshold=np.quantile(scan(paths('0',1)).max(1),.95)
with open('switch.csv','w') as f:
 o=csv.writer(f,lineterminator='\n')
 o.writerow(['after','detected','detected_and_within_one_block','median_abs_blocks_when_detected'])
 for label in worlds:
  d=scan(paths(label,2))
  found=d.max(1)>threshold
  err=np.abs(4+d.argmax(1)-8)
  o.writerow([label,found.mean(),(found&(err<=1)).mean(),np.median(err[found])])
print(direction)
# Scale-free check: use ranks within each block, with midranks at ties.
from scipy.stats import rankdata
def scores(z,n):
 z=z[:len(z)//n*n].reshape(-1,n,2)
 y=rankdata(z[:,:,1],axis=1)/n
 return -(direction[z[:,:,0]]*(y-y.mean(1,keepdims=True))).mean(1)
with open('rank_scan.csv','w') as f:
 o=csv.writer(f,lineterminator='\n')
 o.writerow(['after','detected','detected_and_within_one_block'])
 threshold=np.quantile(scan(paths('0',1)).max(1),.95)
 for label in worlds:
  d=scan(paths(label,2))
  found=d.max(1)>threshold
  err=np.abs(4+d.argmax(1)-8)
  o.writerow([label,found.mean(),(found&(err<=1)).mean()])
