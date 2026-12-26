"""Approximate ML, leave-one-card-out and group bootstrap for fit5.py outputs."""
import sys
import numpy as np
from fit5 import grid, search_grid
from scipy.optimize import minimize

def game(p,indices):
    def loss(w):
        a,b=w
        v=p[:,indices].T@np.array([1-a-b,a,b])
        return -np.log(np.maximum(v,1e-200)).sum()
    r=minimize(loss,[.2,.2],method='SLSQP',bounds=[(0,1)]*2,
               constraints=[dict(type='ineq',fun=lambda x:1-x.sum())],
               options={'ftol':1e-11})
    if not r.success:
        raise ValueError(r.message)
    w=np.maximum(0,r.x)
    return w/max(1.,w.sum())

def report(path, groups):
    z=np.loadtxt(path)
    w=z[:,:2]
    p=z[:,2:]
    ids=np.arange(p.shape[1])
    n_fixed=len(search_grid())
    pure=np.array([p[np.all(w==v,axis=1)][0] for v in [[0,0],[1,0],[0,1]]])
    x=game(pure,ids)
    print('game',x,np.log(np.r_[1-x.sum(),x]@pure).sum())
    print('zeros', (pure==0).sum(1))
    # A common, non-adaptive simplex grid for model comparison.
    g=grid(100)
    test=np.c_[1-g.sum(1),g]@pure
    with np.errstate(divide='ignore',invalid='ignore'):
        edge=w[:,0]==0
        for name,xx,pp in [('game',g,test),('decision',w,p),('AC',w[edge],p[edge])]:
            ll=np.log(np.maximum(pp,0))
            scores=ll.sum(1)
            k=scores.argmax()
            alpha=xx.sum(1)
            beta=xx[:,1]/alpha
            print(name,xx[k],alpha[k],beta[k],scores[k])
            for sel in [xx[:,0]==0,xx[:,1]==0]:
                j=np.where(sel,scores,-np.inf).argmax()
                print('edge',xx[j],scores[j])
            for a in (alpha,beta):
                v=a[scores>=scores[k]-1.92]
                print('profile support',np.nanmin(v),np.nanmax(v))
            cv=[]
            for held in groups:
                train=np.setdiff1d(ids,held)
                if name=='game':
                    t=game(pure,train)
                    cv.append(np.log(np.r_[1-t.sum(),t]@pure[:,held]).sum())
                else:
                    # Exclude the adaptive refinement in cross-validation.
                    v=ll[:n_fixed] if name=="decision" else np.log(p[:n_fixed][edge[:n_fixed]])
                    cv.append(v[v[:,train].sum(1).argmax(),held].sum())
            print('cv',sum(cv))
            if name!='game':
                rng=np.random.default_rng(411)
                counts=rng.multinomial(len(ids),np.ones(len(ids))/len(ids),size=5000)
                # A zero likelihood only rules out a model if that card was drawn.
                ranks=counts@np.where(np.isfinite(ll),ll,-1e10).T
                best=ranks.argmax(1)
                print('bootstrap',np.nanpercentile([alpha[best],beta[best]],[5,50,95],axis=1))
                print('beta=1', (beta[best]==1).mean())


if __name__=='__main__':
    n=np.loadtxt(sys.argv[1]+"0").shape[1]-2
    labels=np.loadtxt(sys.argv[2],dtype=str,ndmin=1) if len(sys.argv)>2 else np.arange(n)
    if labels.shape!=(n,) or len(np.unique(labels))<2:
        raise ValueError("Supply one fold label per card and at least two folds")
    groups=[np.flatnonzero(labels==label) for label in np.unique(labels)]
    for alt in (0,1):
        report(sys.argv[1]+str(alt),groups)
