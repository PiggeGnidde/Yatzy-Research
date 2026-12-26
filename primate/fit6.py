"""Profile v6 on a prespecified grid, then propose local refinement points."""
import sys
import numpy as np
from scipy.interpolate import CubicSpline
from scipy.optimize import minimize
from grid6 import grid,alpha,beta,eps

def ll(path,n):
    p=np.loadtxt(path,ndmin=2)[:,:n]
    if not (np.isfinite(p).all() and (p>=0).all() and (p<=1).all()):
        raise ValueError("Invalid card probabilities")
    with np.errstate(divide='ignore'):
        return np.log(p)

def groups(path):
    # Each row carries player and sheet IDs. Player zero is reserved for transfer.
    m,s=np.loadtxt(path,dtype=int,unpack=True)
    train=m>0
    if np.any(m<0) or not np.any(~train) or len(np.unique(m[train]))<2:
        raise ValueError("Use player zero for target and at least two positive training IDs")
    selections={f'P{i}':m==i for i in np.unique(m[train])}
    selections['pool']=train
    for i in np.unique(m[train]):
        selections[f'exclude{i}']=train&(m!=i)
    selections['target']=~train
    return m,s,selections

def propose(y,model):
    a,b,e=grid.T
    valid={'full':a>=0,'light':b==1,'noise':a==0,'AB':b==0}[model]
    ids=np.flatnonzero(valid)
    k=ids[y[ids].argmax()]
    if not np.isfinite(y[k]): raise ValueError('No feasible point')
    # Avoid singular endpoints when a card has zero probability at zero noise.
    ix=np.arange(len(grid)).reshape(-1,len(eps))
    ix=np.vstack([np.repeat(ix[:1],len(beta),axis=0),ix[1:]]).reshape(len(alpha),len(beta),-1)
    start=int(not np.all(np.isfinite(y[ix[:-1,:,0]])))
    cube=y[ix[:-1,:,start:]]
    axes=[np.array(alpha[:-1]),np.array(beta),np.array(eps[start:])*100]
    basis=[CubicSpline(x,np.eye(len(x))) for x in axes]
    def objective(t):
        u,v,w=[fn(z) for fn,z in zip(basis,t)]
        return -((u@cube.reshape(len(u),-1)).reshape(len(v),-1)@w)@v
    bounds=[(x[0],x[-1]) for x in axes]
    if model=='light': bounds[1]=(1,1)
    if model=='noise': bounds[:2]=[(0,0),(1,1)]
    if model=='AB':bounds[1]=(0,0)
    z=grid[k]*[1,1,100]
    sol=minimize(objective,z,bounds=bounds,method='L-BFGS-B',options={'ftol':1e-14})
    return grid[k],sol.x/[1,1,100]

if __name__=='__main__':
    m,s,masks=groups(sys.argv[1])
    logp=ll(sys.argv[2],len(grid))
    # Exclude each card incompatible with all deterministic mixtures in turn.
    for j in np.flatnonzero((m>0)&~np.isfinite(logp[:,grid[:,2]==0]).any(1)):
        for label in ('pool',f'P{m[j]}'):
            masks[f'{label}_omit{j}']=masks[label]&(np.arange(len(m))!=j)
    with open(sys.argv[3],'w') as f:
        for name,mask in masks.items():
            y=logp[mask].sum(0)
            for model in ['full','light','noise','AB']:
                x,z=propose(y,model)
                print(name,model,*x,*z,file=f)
                if model=='full':print(name,z)
