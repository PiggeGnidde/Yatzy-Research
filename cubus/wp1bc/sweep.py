"""WP1b,c. Run from any path using Python + NumPy. The last 20k games are evaluated."""
import csv
from pathlib import Path
import numpy as np
base = Path(__file__).resolve().parent
x,t,m=np.fromfile(base.parent/'wp1/events',np.uint8).reshape(-1,3).T
assert (t==2).sum()==30000
rng=np.random.default_rng(42)
gaps=rng.lognormal(-.5*.45**2,.45,len(t))*np.choose(t,[2,5,20])
start=np.flatnonzero(t==2)[9999]+1
s=np.r_[start, start+1+np.flatnonzero((m[start:]>0)|(t[start:]>0))]
F=x[s[:-1]].astype(int)-1
W=np.add.reduceat(gaps,s[:-1])
assert s[-1]==len(t) and np.diff(s).max()<=3
print(len(W),'landings')
shuffled=np.random.default_rng(137).permutation(F)
def compute(n,faces,w,kind):
    B=len(faces)//n
    a=faces[:B*n].reshape(B,n)
    b=w[:B*n].reshape(B,n)
    row=np.arange(B)
    if kind in ('last','champion'):
        # 3 bits, 6 = missing, plus optional 4-bit confidence
        cand=np.full(B,6)
        conf=np.zeros(B,int)
        for i in range(n):
            pulse=b[:,i]>=3.5
            if kind=='last':
                cand[pulse]=a[pulse,i]
            else:
                install=(conf==0)&pulse
                cand[install]=a[install,i]
                match=(cand==a[:,i])
                conf=np.clip(conf+match*np.where(pulse,1,-1),0,15)
        top=np.where(cand==6,1./6,cand==5)
        return [B,top.mean(),top.std()/np.sqrt(B),'','']
    score=np.zeros((B,6),int)
    med=np.zeros(B,int)
    adaptive=kind in ('WP1','small')
    if adaptive:
        tick=np.minimum(63,np.rint(4*b)).astype(int) if kind=='WP1' else np.minimum(7,np.rint(b)).astype(int)
        limit=127 if kind=='WP1' else 7
    else:
        limit=2**(int(kind)-1)
    for i in range(n):
        if adaptive:
            delta=np.sign(tick[:,i]-med)
            med+=delta
            if kind=='small': np.minimum(med,3,out=med)
        else:
            delta=np.where(b[:,i]>=3.5,1,-1)
        ix=row,a[:,i]
        score[ix]=np.clip(score[ix]+delta,-limit,limit if adaptive else limit-1)
        if adaptive:
            reset=np.max(abs(score),axis=1)>=limit
            score[reset]=np.trunc(score[reset]/2)
    mx=score==score.max(1)[:,None]
    top=mx[:,5]/mx.sum(1)
    d=score[:,5]-score[:,0]
    return [B,top.mean(),top.std()/np.sqrt(B),((d>0)+.5*(d==0)).mean(),(np.diff(score,axis=1)>0).all(1).mean()]

def report(keys,rows,name):
    with open(base/name,'w',newline='') as fout:
        writer=csv.writer(fout,lineterminator='\n')
        writer.writerow(keys.split()+['blocks','top6','rough_se_top6','pair6over1','strict_order'])
        for row in rows:
            writer.writerow([round(float(i),6) if isinstance(i,(float,np.floating)) else i for i in row])

def mem():
    for ctrl,f,w in [('normal',F,W),('shuffled',shuffled,W),('no_clock',F,np.zeros_like(W))]:
        for n in (128,512,1024):
            for arch,bits in [('last',4),('champion',8),('2',16),('4',28),('small',32),('5',34),('10',64),('WP1',63)]:
                yield [ctrl,n,arch,bits]+compute(n,f,w,arch)
def jitter():
    for n in (128,512,1024):
        B=len(F)//n
        rnd=np.random.default_rng(210+n)
        for source,z in [('jitter',rnd.standard_normal((B,n))),('drift',rnd.standard_normal((B,1)))]:
            for cv in (0.,.1,.25,.5,.75,1.,1.5,2.,3.):
                sig=np.sqrt(np.log1p(cv**2))
                w=W[:B*n].reshape(B,n)*np.exp(sig*z-.5*sig**2)
                yield [n,source,cv]+compute(n,F,w.ravel(),'WP1')
report('world N architecture bits',mem(),'memory.csv')
report('N noise cv',jitter(),'clock.csv')
