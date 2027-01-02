"""Offline rest-only inference with one vibration sample per 250 ms bin."""
import numpy as np
from scipy.special import ndtr, ndtri
from scipy.optimize import minimize

a, n, face, end, release = np.fromfile('motion.local',np.uint8).reshape(-1,5).T
assert np.array_equal(np.column_stack([face,end,release]).ravel(),np.fromfile('../wp1/events',np.uint8))
rng = np.random.default_rng(20270103)
# Time until next global impact, rounded per interval. One bin minimum.
duration = np.maximum(1,np.rint(4*rng.lognormal(-.45**2/2,.45,len(n))*np.choose(end,[2,5,20]))).astype(int)
starts = np.flatnonzero(a)
bins = np.add.reduceat(duration,starts)-1
impacts = np.add.reduceat(n.astype(int)*(a==0),starts)
print('Calibration truth, other dice moving when Alice rests:',np.bincount(n[a==0]).tolist())
print('Rest bins including quiet bins:',bins.sum())
# WP3b. Aggregate independent white Gaussian noise in each rest.
print('WP3b, one-sided 1% test. Columns: sigma, waits, blocks, power, null FPR')
for sigma in [1,3,6]:
    noise = rng.normal(size=len(bins))*np.sqrt(bins)*sigma
    for length in (1,8,32,128,512,2048):
        def group(x):
            return x[:len(x)//length*length].reshape(-1,length).sum(axis=1)
        null = group(noise)
        threshold = ndtri(.99)*sigma*np.sqrt(group(bins))
        print(sigma,length,len(null),round(np.mean(null+group(impacts)>threshold),5),round(np.mean(null>threshold),5))

# WP3c. Histogram samples. No knowledge of global impacts is passed to the fit.
edges = np.r_[-np.inf,np.arange(-8,14.01,.25),np.inf]
def matrix(gain,sigma):
    return np.diff(ndtr((edges[:,None]-gain*np.arange(8))/sigma),axis=0)
def select(h,gain,sigma):
    D = matrix(gain,sigma)
    scores=[]
    weights=[]
    for k in range(8):
        d = D[:,:k+1]
        def fun(w):
            p = d@w+1e-35
            return -h@np.log(p)/h.sum()+w.sum()-1,1-d.T@(h/p)/h.sum()
        opt=minimize(fun,np.full(k+1,1/(k+1)),jac=True,method='SLSQP',
                     bounds=[(1e-12,1.)]*(k+1),options=dict(ftol=1e-14,maxiter=3000))
        assert opt.success
        weights.append(opt.x/opt.x.sum())
        scores.append(2*h.sum()*opt.fun+k*np.log(h.sum()))
    best=np.argmin(scores)
    expect=h.sum()*(D[:,:best+1]@weights[best])
    dev=2*h@np.log((h+1e-35)/(expect+1e-35))
    return best,float(dev)

# Nonoverlapping windows in personal landing order, no game boundaries.
# Include the final rest up to a hypothetical next game.
def sample(b,e,sigma):
    counts=np.bincount(n[b:e][a[b:e]==0],minlength=5)
    counts[0]=duration[b:e].sum()-(e-b)
    return sum(rng.multinomial(c,p) for c,p in zip(counts,matrix(1,sigma).T))
split=np.r_[starts[np.arange(10)*len(starts)//10],len(a)]
print('WP3c, sigma, assumed gain, K per tenth, pooled K, pooled deviance')
for sigma in [.5,1,2]:
    hh=[sample(i,j,sigma) for i,j in zip(split[:-1],split[1:])]
    for gain in ([1,.9,1.1] if sigma==1 else [1]):
        k=[int(select(h,gain,sigma)[0]) for h in hh]
        best,dev=select(sum(hh),gain,sigma)
        print(sigma,gain,k,best,round(dev,1))
    null=rng.multinomial(int(bins.sum()),matrix(1,sigma)[:,0])
    print('Noise only, pooled K',select(null,1,sigma)[0])
