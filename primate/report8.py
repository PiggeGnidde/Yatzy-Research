"""Profile aversion to scoring zero at fixed Y and beta=0."""
import sys
import csv
from pathlib import Path
import numpy as np
from fit6 import groups,ll

def report(base,d,y):
    m,s,masks=groups(base/'folds')
    x=np.loadtxt(base/'cards',int)
    grid=np.loadtxt(d/'grid')
    old=np.loadtxt(base/'grid')
    keep=(old[:,0]==0)|(old[:,1]==0)
    assert np.allclose(old[keep],grid)
    logs=[ll(base/f'raw{y}',len(old))[:,keep]]
    params=[(0,0)]
    for p in sorted(d.glob(f'raw{y}_*')):
        _,cost,instant=p.name.split('_')
        logs.append(ll(p,len(grid)))
        params.append((float(cost),int(instant)))
    L=np.stack(logs,axis=1)
    def fit(mask,available):
        sums=L[mask].sum(0)
        sums[~available]=-np.inf
        return np.unravel_index(sums.argmax(),sums.shape)
    rows=[]; folds=[]; transfer=[]
    def record(label,available):
        for name,ids in masks.items():
            i,j=fit(ids,available)
            if name.startswith('exclude'):continue
            val=L[:,i,j]
            v=None
            if name=='pool':
                v=0
                for a in np.unique(m[m>0]):
                    k,h=fit(masks[f'exclude{a}'],available)
                    held=L[m==a,k,h].sum()
                    v+=held
                    folds.append([label,*params[i],a,*params[k],*grid[h],held])
                for sheet in np.unique(s[m==0]):
                    transfer.append([label,*params[i],sheet,val[(m==0)&(s==sheet)].sum()])
            rows.append([name,label,y,*params[i],*grid[j],val[ids].sum(),v,
                         val[m==0].sum() if name=='pool' else None])
    for i,setting in enumerate(params):
        record('fixed',np.arange(len(params))==i)
    for k in (0,1):
        record(['planned','instant'][k],np.array([a==0 or b==k for a,b in params]))
    record('free',np.ones(len(params),bool))
    for path,header,body in [
        ('held','model cost instant player refitCost refitInstant alpha beta epsilon logL',folds),
        ('transfer','model cost instant sheet logL',transfer)]:
        with open(d/f'{path}{y}.csv','w',newline='') as f:
            w=csv.writer(f);w.writerow(header.split());w.writerows(body)
    with open(d/f'fits{y}.csv','w',newline='') as f:
        w=csv.writer(f)
        w.writerow('sample mode Y cost instant alpha beta epsilon logL playerCV transfer'.split())
        w.writerows(rows)
    for row in rows:
        if row[0]=='pool':print(' '.join(str(round(float(a),4)) if i>1 else a for i,a in enumerate(row)))
    with open(d/'observed.csv','w',newline='') as f:
        w=csv.writer(f);w.writerow(['sample','zeros','mean','bonus','yatzy']+[f'zero{i}' for i in range(15)])
        for name,ids in masks.items():
            if name.startswith('exclude'):continue
            c=x[ids];bon=c[:,:6].sum(1)>=63
            w.writerow([name,(c==0).sum(1).mean(),(c.sum(1)+50*bon).mean(),bon.mean(),(c[:,14]>0).mean(),*(c==0).mean(0)])
if __name__=='__main__':report(Path(sys.argv[1]),Path(sys.argv[2]),int(sys.argv[3]))
