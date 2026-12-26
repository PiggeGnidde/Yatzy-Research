"""Score proposed points by fresh DP, then evaluate fixed training fits."""
import numpy as np
from fit6 import groups,ll
from grid6 import grid
import sys
groups_path,raw,proposals,refined=sys.argv[1:]
m,s,masks=groups(groups_path)
base=ll(raw,len(grid))
rows=np.loadtxt(proposals,str)
valid=ll(refined,len(rows))
params=np.vstack([grid,rows[:,5:].astype(float)])
values=np.hstack([base,valid])
for name in np.unique(rows[:,0]):
    if '_omit' in name:
        key,j=name.split('_omit')
        masks[name]=masks[key]&(np.arange(len(m))!=int(j))
fits={}
for label,model,*_ in rows:
    a,b,e=grid.T
    ok={'full':a>=0,'light':b==1,'noise':a==0,'AB':b==0}[model]
    # Only use refinement points proposed on this training subset.
    extra=(rows[:,0]==label)
    if model=='light':extra &= params[len(grid):,1]==1
    if model=='noise':extra &= params[len(grid):,0]==0
    if model=='AB':extra &= (params[len(grid):,1]==0)|(params[len(grid):,0]==0)
    subset=masks[label]
    v=values[subset].sum(0)
    k=np.argmax(np.where(np.r_[ok,extra],v,-np.inf))
    fits[label,model]=k
    if label.startswith("exclude"):continue
    print(label,model,params[k].round(5),round(v[k],4))
    if model!='full':continue
    # A finite-grid support check, never use refinements from other groups.
    prof=params[(v>=v[k]-1.92)&np.r_[ok,extra]]
    print('support',prof.min(0),prof.max(0))

    # Resample entire game sheets to account for shared sessions.
    mat=base[subset]
    _,inv=np.unique(s[subset],return_inverse=True)
    N=inv.max()+1
    draws=np.random.default_rng(42).multinomial(N,np.ones(N)/N,size=3000)
    scores=draws[:,inv]@np.where(np.isfinite(mat),mat,-1e9)
    opt=grid[scores.argmax(1)]
    print('p05/p95',np.quantile(opt,[.05,.95],axis=0).round(4).ravel(),
          'corr',round(np.corrcoef(opt[:,0],opt[:,2])[0,1],3))
    # Profiled submodel maxima at the sampled parameter points.
    for title,keep in [('no_noise',(params[:,2]==0)&np.r_[ok,extra]),('no_bonus_preference',(params[:,0]==0)&np.r_[ok,extra])]:
        print(title,round(v[k]-v[keep].max(),4))
for model in ['full','light','noise','AB']:
    k=fits['pool',model]
    print('transfer',model,params[k],values[m==0,k].sum(),
          'held-out player',sum(values[m==i,fits[f'exclude{i}',model]].sum() for i in np.unique(m[m>0])))
for name in masks:
    if name.startswith('P') and '_omit' not in name:
        print(name,'on target',values[m==0,fits[name,'full']].sum())
print('A on target' ,base[m==0,0].sum())
print('fixed v5 AC (.318) on target',base[m==0][:,np.all(grid==[.318,1,0],axis=1)].sum())
print('per-card scores relative to A', (values[m==0,fits['pool','full']]-base[m==0,0]).round(2))
