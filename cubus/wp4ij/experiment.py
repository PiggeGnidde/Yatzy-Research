import numpy as np
import csv
from pathlib import Path
out=Path(__file__).resolve().parent
def save(name,keys,rows):
    with open(out/name,'w',newline='') as f:
        wr=csv.writer(f,lineterminator='\n')
        wr.writerow(keys.split());wr.writerows(rows)

def portfolios():
    payoffs=[]
    # 100 equiprobable topics. If useful one old topic is queried.
    r=np.random.default_rng(411)
    n=200000
    a,b,c,d,e=r.random((5,n))
    for label,q,h,s,m,w in [
        ('base',.5,20,.96,.8,1.),('rare',.1,20,.96,.8,1.),
        ('remote',.5,100,.96,.8,1.),('durable',.5,100,.999,.8,1.),
        ('leaky',.5,20,.75,.8,1.),('egoist',.5,20,.96,.8,0.),
        ('no_legacy',.5,20,0.,.8,1.),('certain',1.,20,.96,.8,1.)]:
        gain=q*((1-m)+m*w*np.mean(s**np.arange(1,h+1)))
        k=np.arange(101)
        cost=.001*k+.00002*k*k
        ev=gain*k/100-cost
        j=ev.argmax()
        payoffs.append(ev)
        pay=(a<q)*np.where(b<m,w*(d<s**(1+np.floor(c*h))),1.)
        sample=pay*(e<j/100)-cost[j]
        yield [label,q,h,s,m,w,j,ev[j],sample.mean(),sample.std()/np.sqrt(n),ev[100],ev[67]]
    table=np.array(payoffs)
    regret=table.max(axis=1,keepdims=True)-table
    save('robust.csv','k minEV averageEV maxRegret',zip(k,table.min(0),table.mean(0),regret.max(0)))
# Face 0 denotes each context's common answer in a shared coordinate frame.
def run(r,shape,genes,steps,copies=1,loss=.03,tagloss=0,measure=False,guesserror=0.,delay=0):
    default=r.random(shape+(24,))>=.25
    truth=(~default)*r.integers(1,6,default.shape)
    taught=truth
    outputs=[]
    q=np.random.default_rng(9521)
    for g in range(1,steps+1):
        # A misrecalled default can be any of the five other orientations.
        guess=0
        if guesserror:
            guess=(q.random(default.shape)<guesserror)*q.integers(1,6,default.shape)
        # Each idle tick can detach the prediction from its context.
        novelty=(taught!=guess)&(r.random(default.shape)>=(1-(1-tagloss)**delay))
        bids=r.random(default.shape)+novelty*genes[...,None]
        # Uniform tie noise, fixed eight places.
        stored=bids>=np.partition(bids,-8,axis=-1)[...,-8,None]
        survived=r.random(default.shape)>=loss**copies
        taught=taught*stored*survived
        if measure and g in [1,10,50,100]:
            retention=(taught!=0).sum()/(~default).sum()
            outputs.append([g,(truth==taught).mean(),retention,
                           ((truth==taught).mean(axis=-1)).std()/np.sqrt(shape[0]),
                           (stored&default).sum()/default.sum(),
                           (stored&~default).sum()/(~default).sum()])
    if measure:return outputs
    return (truth==taught).mean(axis=(-2,-1))

def evolve(seed):
    r=np.random.default_rng(seed)
    pop=np.zeros(12)
    for it in range(15):
        score=run(r,(12,96),pop[:,None],3)
        best=pop[np.argsort(-score)[:4]]
        pop=np.r_[best[0],np.clip(r.choice(best,11)+r.normal(0,.15,11),-1,1)]
    return best[0]
if __name__=='__main__':
    save('portfolio.csv','world q H s m w k_opt net_opt net_sim se net_all net_fixed67',portfolios())
    genes=np.array([evolve(i) for i in range(20)])
    np.savetxt(out/'genes.csv',genes,header='priority',comments='')
    rows=[]
    for arm,copies,loss,tagloss in [('passive',1,.03,0),('guess',1,.03,0),('delay',1,.03,0),
                                     ('teach',2,.03,0),('private_review',2,.03,0),
                                     ('distracted_delay',1,.03,.05),('perfect_copy',1,0.,0),
                                     ('no_selection',1,.03,0),('blind_priority',1,.03,1.)]:
        weights=np.repeat(genes,500) if arm!='no_selection' else np.zeros(10000)
        for row in run(np.random.default_rng(49101),(10000,),weights,100,copies,loss,tagloss,True,delay=1):
            rows.append([arm,copies,loss,tagloss]+row)
    save('retention.csv','arm copies loss tagloss generation accuracy exception_recall descriptive_se slot_default slot_exception',rows)

    rows=[]
    for arm,copies,error,ticks in [('passive',1,0.,0),('guess',1,.01,0),('delay',1,.01,3),
                                    ('teach',2,.01,3),('private_review',2,.01,3),('passive_noisy',1,.01,0)]:
        weights=np.repeat(genes,500)
        for row in run(np.random.default_rng(49101),(10000,),weights,100,copies,.03,.005,True,error,ticks):
            rows.append([arm,copies,error,ticks]+row)
    save('stress.csv','arm copies guesserror ticks generation accuracy exception_recall descriptive_se slot_default slot_exception',rows)
