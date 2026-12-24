import numpy as np,json
x,a=np.loadtxt('avg').T
b=np.loadtxt('aim')[:,1]
h=np.loadtxt('histogram.csv',delimiter=',',skiprows=1)[::-1,1].cumsum()[:46]
assert np.all(b>=a) and np.all(np.diff(a)>0) and np.all(np.diff(b)>0)
data=np.column_stack([x,a,b,h]).tolist()[::-1]
open('Yatzy-rekord.html','w').write(open('base.html').read().replace('DATAHERE',json.dumps(data)))
np.savetxt('tail.csv',np.column_stack([x,a,b,1/a,1/b,np.ceil(np.log(.5)/np.log1p(-a)),np.ceil(np.log(.5)/np.log1p(-b)),h])[::-1],delimiter=',',header='points,p_meanStrategy,p_targetStrategy,wait_mean,wait_target,n50_mean,n50_target,empirical_count_19rules_1M',comments='',fmt='%.15g')
