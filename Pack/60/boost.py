import numpy as np
from sklearn.ensemble import HistGradientBoostingRegressor as H
X=np.memmap('X','i1','r').reshape(-1,54)
y=np.fromfile('Y','f').astype(float)
rng=np.random.default_rng(116)
for r in (0,1):
 mask=np.flatnonzero((y>=0)&((X[:,0]>0)==r)&(X[:,49]>1))
 idx=rng.choice(mask,min(1200000,len(mask)),replace=False)
 clf=H(max_iter=110,learning_rate=.16,max_leaf_nodes=47,min_samples_leaf=65,early_stopping=False,random_state=5,verbose=0)
 clf.fit(X[idx],np.log1p(y[idx]*3))
 with open('forest'+str(r),'w') as f:
  for t in clf._predictors:
   nodes=t[0].nodes
   print(len(nodes),file=f)
   for a in nodes: print(-1 if a['is_leaf'] else a['feature_idx'],int(np.floor(a['num_threshold'])),a['left'],a['right'],a['value'],file=f)
 print(r,len(idx),flush=True)
