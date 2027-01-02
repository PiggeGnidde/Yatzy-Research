"""WP4f,g. Two-part codes for Alice's rest and a read-only message to a novice."""
import itertools
from pathlib import Path
import numpy as np

FACE = np.arange(6)
# A six-bit index specifies a Bernoulli parameter away from 0 and 1.
P = (np.arange(64) + .5)/64
# A complement is the same partition. Label 0 is always in the first group.
GROUP = np.array([[0]+list(map(int,f'{i:05b}')) for i in range(1,32)])
ORDER = np.array(list(itertools.permutations(FACE)))
NAMES = ['constant','partition','gradient','table']
COST = np.array([8,19,24,38])
def fmt(i,b): return format(i,'0%db'%b)

def observations():
    f,t,m=np.fromfile(Path('../wp1/events'),np.uint8).reshape(-1,3).T
    start=np.r_[0,np.flatnonzero((m>0)|(t>0))+1]
    waits=np.random.default_rng(411).lognormal(-.45**2/2,.45,len(t))*np.choose(t,[2,5,20])
    ticks=np.minimum(63,np.rint(4*np.add.reduceat(waits,start[:-1])))
    # Anonymous, fixed mapping. No semantic face numbers enter the model search.
    x=np.array([2,4,0,5,1,3])[f[start[:-1]]-1]
    border=np.searchsorted(start,np.flatnonzero(t==2)[19999]+1)
    return x,(ticks>12).astype(int),border

def counts(x,y):
    return np.bincount(x+6*y,minlength=12).reshape(2,6)

def loss(c,p):
    return -np.log2(1-p)@c[0]-np.log2(p)@c[1]

def decode(packet):
    model=int(packet[:2],2)
    assert len(packet)==COST[model]
    fields=iter(packet[2:])
    def read(b): return int(''.join(itertools.islice(fields,b)),2)
    if model==0: return np.full(6,P[read(6)])
    if model==1:
        labels=GROUP[read(5)]
        return np.array([P[read(6)],P[read(6)]])[labels]
    if model==2:
        order=ORDER[read(10)]
        return np.linspace(P[read(6)],P[read(6)],6)[order]
    return np.array([P[read(6)] for i in FACE])

def fit(c):
    # Quantize each independent MLE by exact search on the 64-point grid.
    def opt(z):
        return np.argmin(-z[0,...,None]*np.log2(1-P)-z[1,...,None]*np.log2(P),axis=-1)
    messages=['00'+fmt(opt(c.sum(1)),6)]
    q0,q1=opt(c@(1-GROUP).T),opt(c@GROUP.T)
    j=loss(c,np.where(GROUP,P[q1,None],P[q0,None])).argmin()
    messages.append('01'+fmt(j,5)+fmt(q0[j],6)+fmt(q1[j],6))
    # Profile search: sort observed proportions, then optimize the endpoints.
    order=np.argsort(np.argsort((c[1]+.5)/(c.sum(0)+1),kind='stable'))
    j=np.where((ORDER==order).all(1))[0][0]
    lo,hi=np.triu_indices(64)
    pred=P[lo,None]+(P[hi,None]-P[lo,None])*order/5
    k=loss(c,pred).argmin()
    messages.append('10'+fmt(j,10)+fmt(lo[k],6)+fmt(hi[k],6))
    messages.append('11'+''.join(fmt(i,6) for i in opt(c)))
    scores=np.array([len(msg)+loss(c,decode(msg)) for msg in messages])
    return messages,scores

def transfer(x,y,msg):
    # KT sequential prediction, one independent estimate per face.
    p=decode(msg)
    seq=np.arange(len(x))
    prob=np.empty(len(x))
    for j in FACE:
        ix=seq[x==j]
        prob[ix]=(.5+np.cumsum(y[ix])-y[ix])/(1+np.arange(len(ix)))
    def surprise(v): return -np.log2(np.where(y,v,1-v))
    return np.column_stack((surprise(prob),surprise(p[x]),surprise(p[(x+1)%6])))

def main():
    x,y,b=observations()
    rng=np.random.default_rng(424)
    print('Train and test counts',b,len(y)-b)
    for label,z in [('Bellman',y),('shuffled',np.r_[rng.permutation(y[:b]),rng.permutation(y[b:])])]:
        print(label)
        print('n windows constant partition gradient table (#wins)')
        for n in [64,256,1024,4096,16384]:
            winners=[]
            for j in range(min(128,b//n)):
                sl=slice(n*j,n*(j+1))
                winners.append(fit(counts(x[sl],z[sl]))[1].argmin())
            print(n,len(winners),*np.bincount(winners,minlength=4))
        msgs,scores=fit(counts(x[:b],z[:b]))
        test=counts(x[b:],z[b:])
        print('model header train_delta_bits test_bits_per_wait')
        for k,m in enumerate(msgs):
            print(NAMES[k],len(m),round(scores[k]-scores.min(),2),round(loss(test,decode(m))/(len(y)-b),7))
        msg=msgs[scores.argmin()]
        print('packet',msg,'anonymous probabilities',decode(msg).round(5).tolist())
        # Agency and blind law differ only in a framing bit. Predictions coincide.
        laws=['0'+msg,'1'+msg]
        assert np.array_equal(*[decode(a[1:]) for a in laws])
        print('semantic length each',len(laws[0]),'log2 likelihood ratio',0)
        print('n blocks KT unaided, received incl. packet, cyclic mismatch incl. packet, mean savings, SE across blocks, savings per student in classes of 3, savings vs 9-bit constant')
        for n in [16,64,256,1024,4096,16384]:
            B=(len(y)-b)//n
            trials=np.array([transfer(x[j:j+n],z[j:j+n],msg).sum(0)
                             for j in range(b,b+B*n,n)])
            trials[:,1:]+=len(msg)+1
            gain=trials[:,0]-trials[:,1]
            print(n,B,*np.round(trials.mean(0),3),round(gain.mean(),3),round(gain.std(ddof=1)/np.sqrt(B),3),round(gain.mean()+2*(len(msg)+1)/3,3),round((9+loss(counts(x[b:b+B*n],z[b:b+B*n]),decode(msgs[0]))/B)-trials[:,1].mean(),3))
if __name__=='__main__': main()
