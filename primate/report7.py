"""Finite-menu v7 fits and frozen validation. No individual cards are published."""
from pathlib import Path
import csv
import sys
import numpy as np
from fit6 import groups, ll
from grid7 import grid

def write(path, cols, records):
    with open(path,'w',newline='') as f:
        w=csv.writer(f)
        w.writerow(cols.split())
        w.writerows(records)

def results(folder,levels,bootstrap=2000):
    d=Path(folder)
    m,s,masks=groups(d/'folds')
    x=np.loadtxt(d/'cards',dtype=int)
    if x.shape!=(len(m),15):raise ValueError("Check input alignment")
    y=np.repeat(levels,len(grid))
    params=np.c_[y,np.tile(grid,(len(levels),1))]
    a,b,e=params[:,1:].T
    logp=np.column_stack([ll(d/f'raw{v}',len(grid)) for v in levels])
    if len(logp)!=len(m):raise ValueError("Missing card likelihoods")
    real=x.sum(1)+50*(x[:,:6].sum(1)>=63)
    train=m>0
    target=~train
    # Fixed sensitivity check: games outside the support of noiseless v5.
    miss=train & ~np.isfinite(logp[:,(y==50)&(e==0)]).any(1)
    if miss.any() and (train&~miss).any():
        masks['sensitivity']=train&~miss
    controls={'v7':y>0,'v6':y==50,'light':b==1,'AB':(b==0)|(a==0),
              'no_alpha':a==0,'no_lapse':e==0}
    fits={}
    rows=[]; profiles=[]; draws=[]; checks=[]
    for name,ids in masks.items():
        total=logp[ids].sum(0)
        for key,valid in controls.items():
            k=np.where(valid,total,-np.inf).argmax()
            if not np.isfinite(total[k]):
                if key=='v7':raise RuntimeError('No valid policy')
                continue
            fits[name,key]=k
            rows.append([name,key,ids.sum(),*params[k],total[k]])
        if name.startswith('exclude'):continue
        best=fits[name,'v7']
        for v in levels:
            k=np.where(y==v,total,-np.inf).argmax()
            profiles.append([name,*params[k],total[k],total[k]-total[best]])
        # Resample sheets rather than individual columns.
        _,inv=np.unique(s[ids],return_inverse=True)
        n=inv.max()+1
        counts=np.random.default_rng(42).multinomial(n,np.ones(n)/n,size=bootstrap)
        rank=counts[:,inv]@np.where(np.isfinite(logp[ids]),logp[ids],-1e9)
        chosen=params[rank.argmax(1)]
        for col,label in enumerate(['Y','alpha','beta','epsilon']):
            draws.append([name,label,*np.quantile(chosen[:,col],[.05,.5,.95])])
        draws.append([name,'corr_alpha_epsilon',0,np.corrcoef(chosen[:,1],chosen[:,3])[0,1],0])
        checks.append([name,ids.sum(),real[ids].mean(),(x[ids,14]==50).mean(),
                       (x[ids,:6].sum(1)>=63).mean(),x[ids,13].mean()])
    write(d/'fits.csv','sample model n Y alpha beta epsilon logL',rows)
    write(d/'profile.csv','sample Y alpha beta epsilon logL delta',profiles)
    write(d/'bootstrap.csv','sample parameter q05 median q95',draws)
    write(d/'observed.csv','sample n score yatzy bonus chance',checks)
    pred=[]
    for key in controls:
        if ('pool',key) not in fits:continue
        k=fits['pool',key]
        cv=0
        for i in np.unique(m[train]):
            v=fits.get((f'exclude{i}',key))
            cv+=logp[m==i,v].sum() if v is not None else -np.inf
        pred.append([key,*params[k],logp[train,k].sum(),cv,logp[target,k].sum()])
    write(d/'validation.csv','model Y alpha beta epsilon train playerCV transfer',pred)
    # Parameters of frozen source policies and retrospective fits for simulation.
    to_sim=[]
    for name in masks:
        if name.startswith('exclude') or name=='sensitivity':continue
        for key in ['v6','v7']:
            to_sim.append([name,key,*params[fits[name,key]]])
    write(d/'simulate.csv','sample model Y alpha beta epsilon',to_sim)
    for name in ['pool','target']:
        print(name,params[fits[name,'v7']],logp[masks[name],fits[name,'v7']].sum())
    print('Transfer logL by external game sheet, v7 vs v6')
    for sheet in np.unique(s[target]):
        mask=target&(s==sheet)
        print(sheet, *(logp[mask,fits['pool',v]].sum() for v in ['v7','v6']))

if __name__=='__main__':
    results(sys.argv[1],[50,60,70,80,100,120,150,200,300,500])
