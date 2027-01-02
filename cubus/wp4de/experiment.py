"""WP4d–e. Controlled models of collective inquiry. No imported Yatzy state."""
import csv
import numpy as np
from scipy.stats import binom
lo,hi=.36214,.73419
rng=np.random.default_rng(411)
def economy(N,k,rate=4,share=1,stay=True):
    # Hidden daily state, equal priors. Vote by likelihood; workers do not see payoff until evening.
    m=k*rate
    x=np.arange(m+1)
    ls=np.array([binom.pmf(x,m,p) for p in (lo,hi)])
    guess=((2*lo-1)*ls[0]+(2*hi-1)*ls[1])>=0
    # Conditional on state, all workers initially predict 1. Informed workers follow common signal.
    pr0=ls[:,~guess].sum(axis=1)
    if not stay: pr0[:]=pr0.mean()
    mass=np.zeros(N+1)
    for p,w in zip((lo,hi),pr0):
        for q,a in [(p,1-w),(p*(1-share)+(1-p)*share,w)]:
            mass[:N-k+1]+=.5*a*binom.pmf(np.arange(N-k+1),N-k,q)
    assert abs(mass.sum()-1)<1e-10
    return mass
def val(mass):
    return float(mass@np.arange(len(mass))/(len(mass)-1))
def contests(costs):
    # Groups copy the most food-productive staffing level over 200 fresh days per contender.
    k=np.zeros(256,int)
    for i in range(40):
        b=np.clip(k+rng.choice([-1,1],len(k)),0,len(costs)-1)
        def scores(alloc):
            values=np.zeros(len(k),int)
            for kin in np.unique(alloc):
                sub=alloc==kin
                values[sub]=rng.multinomial(200,costs[kin],size=sub.sum())@np.arange(costs.shape[1])
            return values
        k=np.where(scores(b)>scores(k),b,k)
    return k
with open('economy.csv','w') as f,open('staff.csv','w') as g:
    w=csv.writer(f,lineterminator='\n');h=csv.writer(g,lineterminator='\n')
    w.writerow(['population','model','best_k','food_per_head','gain_vs_none','selected_positive_share','selected_median_k','selected_test_food_per_head','floor_0.55_met_share'])
    h.writerow(['population','model','researchers','expected_food_per_head','final_count_of_256'])
    for N in [5,10,20,50,100]:
        for label,r,c,stable in [('public',4,1,1),('half',4,.5,1),('private',4,0,1),('reset',4,1,0),('slow',1,1,1)]:
            probs=np.stack([economy(N,k,r,c,stable) for k in range(min(20,N)+1)])
            score=np.array(list(map(val,probs)))
            best=score.argmax()
            # Full optimization check even where the evolutionary search is capped.
            assert max(val(economy(N,k,r,c,stable)) for k in range(N+1))<score[best]+1e-10
            selected=contests(probs)
            row=[N,label,best,score[best],score[best]-score[0],(selected>0).mean(),np.median(selected),score[selected].mean(),(score[selected]>=.55).mean()]
            w.writerow(row)
            h.writerows([N,label,k,value,(selected==k).sum()] for k,value in enumerate(score))
            if N in (5,20,50):print(*row)
# WP4e. Readout: expected correctness on uniform single laws and on pairs drawn without replacement.
# For signed alignment a of guessed and true bit, pair prediction is correct iff a_i*a_j = 1.
def measure(a):
    s=a.sum(axis=1)
    q=(a*a).sum(axis=1)
    return np.stack([.5+.5*s/K,.5+.5*(s*s-q)/(K*(K-1)),.5+.5*(s**3-3*q*s+2*s)/(K*(K-1)*(K-2))])
K=48; B=4000;T=200
rng=np.random.default_rng(412)
truth=rng.choice([-1,1],(B,K))
probs=np.where(truth>0,hi,lo)
initial=np.log(hi/lo);failure=np.log((1-hi)/(1-lo))
state=np.zeros((3,B,K)); worlds=['archive','forget_10pct','erase']
traces=np.empty((3,3,T+1,B))
traces[:,:,0]=.5
for t in range(1,T+1):
    for j in range(1,3):
        if j==2:state[j]=0
        else:state[j][rng.random((B,K))<.1]=0
    for _ in range(5):
        ix=np.arange(B),rng.integers(0,K,B)
        bit=rng.random(B)<probs[ix]
        state[:,ix[0],ix[1]]+=np.where(bit,initial,failure)
    for j in range(3):
        a=np.sign(state[j])*truth # zero gives expected alignment under fresh fair guesses
        traces[j,:,t]=measure(a)
with open('culture.csv','w') as f,open('windows.csv','w') as g:
    w=csv.writer(f,lineterminator='\n');h=csv.writer(g,lineterminator='\n')
    w.writerow(['world','target','generation','accuracy','MC_SE'])
    h.writerow(['world','target','gain_0_10','gain_30_40','gain_190_200','mid_minus_start','MC_SE_contrast','lower95','upper95','gain_10_20','adjacent_contrast_SE'])
    for j,name in enumerate(worlds):
        for label,y in [('single',traces[j,0]),('xor_pair',traces[j,1]),('xor_triple',traces[j,2]),('independent_pair',np.full((T+1,B),.5))]:
            w.writerows([name,label,t,x.mean(),x.std(ddof=1)/np.sqrt(B)] for t,x in enumerate(y))
            u,v,z=[y[t+10]-y[t] for t in (0,30,190)]
            d=(v-u).mean();err=(v-u).std(ddof=1)/np.sqrt(B)
            row=[name,label,u.mean(),v.mean(),z.mean(),d,err,d-1.96*err,d+1.96*err,(y[20]-y[10]).mean(),(y[20]-y[10]-u).std(ddof=1)/np.sqrt(B)]
            print(*row);h.writerow(row)
