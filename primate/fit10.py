"""Finite population model. A latent population centre is shared per block.
Each player copies that component with probability rho or independently
redraws from the same base measure. Integrate the four rhos separately."""
import sys,itertools
from pathlib import Path
import numpy as np
import pandas as pd
from scipy.special import logsumexp
from grid10 import curves

def setup(folder,scenario):
    global par,lp,shape,prior,prob,weights,grid,ind,labels,sheets,tag
    tag=scenario
    labels,sheets=np.loadtxt(folder/'folds',int).T
    source=labels>0
    assert set(labels[source])=={1,2,3,4} and (~source).any()
    ys=[100,200,300]; al=[0,.15,.3,.45]; ep=[.001,.003,.006,.02]
    cv=[(c,g) for c,g,v in curves()]
    raw=np.concatenate([np.stack([np.loadtxt(folder/f"{key}{y}") for y in ys],axis=1).reshape(len(labels),len(ys),len(cv),len(al),2) for key in ["low","r"]],axis=-1)
    raw=raw.reshape(len(labels),len(ys),len(cv),len(al),len(ep))
    assert np.isfinite(raw).all() and (raw>0).all() and (raw<=1).all()
    if scenario=='locked':
        raw=raw[:,1:2,:,1:2,2:3];ys=[200];al=[.15];ep=[.006]
    if scenario=='constant':
        take=[i for i,(c,g) in enumerate(cv) if g==0]
        raw=raw[:,:,take];cv=[cv[i] for i in take]
    shape=raw.shape[1:]
    lp=np.log(raw.reshape(len(labels),-1))
    par=pd.DataFrame([[y,c,g,a,e] for y,(c,g),a,e in itertools.product(ys,cv,al,ep)],
                     columns=['Y','cost','gamma','alpha','epsilon'])
    prior=[np.ones(n)/n for n in shape]
    if scenario=='skeptical':
        # Allocate equal mass to no aversion, constant and varying classes.
        prior[1]=np.array([1/3 if c==0 else 1/30 if g==0 else 1/90 for c,g in cv])
    prob=np.prod(np.array(np.meshgrid(*prior,indexing='ij')),axis=0).ravel()
    assert abs(prob.sum()-1)<1e-10
    x,w=np.polynomial.legendre.leggauss(3)
    ix=np.array(list(itertools.product(range(3),repeat=4)))
    weights=np.prod(w[ix]/2,axis=1)
    ind=len(ix)
    grid=np.vstack([(1+x[ix])/2,np.repeat(np.linspace(0,1,21)[:,None],4,axis=1)])

def kernel(data):
    # Leading dimensions are player and quadrature node.
    x=data.reshape(data.shape[:2]+shape)
    for j in range(4):
        if shape[j]==1:continue
        r=grid[:,j].reshape(1,-1,1,1,1,1)
        p=prior[j].reshape((1,)*(j+2)+(-1,)+(1,)*(3-j))
        x=r*x+(1-r)*np.sum(p*x,axis=j+2,keepdims=True)
    return x.reshape(len(data),-1,len(prob))

def fit(total,post=False):
    shift=total.max(1)
    lik=np.exp(total-shift[:,None])
    v=kernel(lik[:,None,:])
    joint=np.prod(v,axis=0)
    ev=joint@prob
    logev=np.log(ev)+shift.sum()
    evidence=np.r_[logev[ind:],np.log(weights@ev[:ind])+shift.sum()]
    if not post:return evidence
    # Conditional parameter posterior given each player's cards, also valid
    # with a row of zeros for a previously unseen player.
    rest=np.array([np.prod(np.delete(v,i,axis=0),axis=0) for i in range(len(total))])
    mass=kernel(rest)*lik[:,None,:]*prob
    def norm(a):return a/a.sum(-1,keepdims=True)
    pooled=norm(mass[:,ind+20])
    single=norm(mass[:,ind])
    hier=norm((mass[:,:ind]*weights[None,:,None]).sum(1))
    center=norm(prob*(weights@joint[:ind]))
    rho=(weights*ev[:ind])@grid[:ind]/(weights@ev[:ind])
    return evidence,single,pooled,hier,center,rho

def summary(name,p):
    c=par.cost.to_numpy();g=par.gamma.to_numpy()
    ans=dict(sample=name,**{'mean_'+k:p@par[k] for k in par})
    for j in [1,3,5,8,12,15]:
        ans[f't{j}']=p@(c*((15-j)/14)**g)
    def quant(x):
        ix=np.argsort(x)
        return x[ix][np.searchsorted(np.cumsum(p[ix]),[.05,.5,.95])]
    ans['q05'],ans['median'],ans['q95']=quant(c)
    ans.update(p_decay=p@(g>0),p_cost16plus=p@(c>=16),p_cost5orless=p@(c<=5))
    return ans

def evaluate(folder,scenario):
    setup(folder,scenario)
    d=folder/scenario;d.mkdir(exist_ok=True)
    def totals(mask):
        return np.array([lp[mask&(labels==i)].sum(0) for i in range(1,5)])
    train=labels>0; t=totals(train)
    evidence,single,pool,hier,center,rho=fit(t,True)
    # A fifth player with no records is equivalent to an extra unit likelihood.
    # Integrating a fifth rho factor is still exact with three nodes.
    _,newI,newP,newH,_,_=fit(np.vstack([t,np.zeros(lp.shape[1])]),True)
    assert np.allclose(newH[:4],hier)
    np.testing.assert_allclose(evidence[0],logsumexp(t+np.log(prob),axis=1).sum())
    np.testing.assert_allclose(evidence[20],logsumexp(t.sum(0)+np.log(prob)))
    print(scenario,'rho',rho,'eb',np.argmax(evidence[:21])/20,flush=True)
    pd.DataFrame({'rho':np.arange(21)/20,'logEvidence':evidence[:21]}).to_csv(d/'profile.csv',index=False)
    pp=par.copy()
    pp['pooled']=pool[0];pp['center']=center;pp['new']=newH[-1]
    for j in range(4):
        pp[f'P{j+1}']=hier[j];pp[f'I{j+1}']=single[j]
    pp.to_csv(d/'posterior.csv',index=False)
    pd.DataFrame([summary(k,pp[k].values) for k in pp.columns[5:]]).to_csv(d/'summary.csv',index=False)
    pd.DataFrame([rho],columns=['Y','curve','alpha','epsilon']).to_csv(d/'sharing.csv',index=False)
    ml=[]
    for name,val in zip(['pool','P1','P2','P3','P4'],[t.sum(0),*t]):
        ml.append(dict(sample=name,**par.iloc[val.argmax()].to_dict(),logL=val.max()))
    pd.DataFrame(ml).to_csv(d/'ml.csv',index=False)
    records=[]
    for mode,groups in [('sheet',sheets),('player',labels)]:
        for i in np.unique(groups[train]):
            held=train&(groups==i)
            a=t-totals(held)
            ev=fit(a)
            eb=ev[:21].argmax()
            scores=(evidence-ev)[[20,0,-1,eb]]
            records.append([mode,i,*scores,eb/20])
    pd.DataFrame(records,columns=['split','id','pooled','independent','hierarchical','EB','rho']).to_csv(d/'cv.csv',index=False)
    ext=np.exp(lp[~train])
    transfer=np.log(ext@np.array([newP[-1],newI[-1],newH[-1]]).T)
    pd.DataFrame(transfer,columns=['pooled','independent','hierarchical']).groupby(sheets[~train]).sum().to_csv(d/'transfer.csv')
    print('done',scenario,flush=True)
if __name__=='__main__':
    for scenario in ('joint','locked','constant','skeptical'):evaluate(Path(sys.argv[1]),scenario)
