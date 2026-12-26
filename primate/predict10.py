"""Simulate each policy once, then average the resulting means under each posterior."""
import os,subprocess,sys,io
import numpy as np,pandas as pd
from pathlib import Path
from grid10 import curves
d=Path(sys.argv[1])
p=pd.read_csv(d/'joint/posterior.csv')
x=np.loadtxt(d/'cards',int)
m=np.loadtxt(d/'folds',int)[:,0]
rows=[]
for y,a in p.groupby('Y'):
    for (alpha,e),part in a.groupby(['alpha','epsilon']):
        data=''.join(' '.join(map(str,v))+'\n' for c,g,v in curves())
        out=subprocess.check_output(['./sim9','4000',str(d/f't{y}'),str(y),str(alpha),str(e)],input=data,text=True,
                     env=dict(os.environ,YATZY_CACHE=str(d/f'p{y}')))
        sim=pd.read_csv(io.StringIO(out),sep=' ')
        sim.index=part.index
        rows.append(sim)
sim=pd.concat(rows).sort_index()
sim['zeros']=sim[[f'zero{i}' for i in range(15)]].sum(1)
metrics=['mean','pBonus','pYatzy','zeros','first3','first5','openingZero']
pred=p.iloc[:,5:].T@sim[metrics]
pred.loc['groupWeighted']=np.average(pred.loc[['P1','P2','P3','P4']],axis=0,weights=np.bincount(m)[1:])
for k,idx in [('train',m>0),('family',m==0)]+[(f'actual{i}',m==i) for i in range(1,5)]:
    z=x[idx]
    b=(z[:,:6].sum(1)>=63).mean()
    pred.loc[k]=[z.sum(1).mean()+50*b,b,(z[:,14]>0).mean(),(z==0).sum(1).mean(),np.nan,np.nan,np.nan]
pred.to_csv(d/'predictions.csv')
