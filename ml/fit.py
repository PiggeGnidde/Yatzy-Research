import numpy as np
from scipy.special import gammaln
from scipy.ndimage import gaussian_filter1d
import sys
Y=np.array(list(map(int,sys.argv[1:])))
assert len(Y)==10 and all(Y[:-1]>=Y[1:]) and Y[-1]==258, "Pass ten descending scores with cutoff 258"
n=np.arange(10,1001)
def ll(p):
 f=1-p[259:].sum()
 return gammaln(n+1)-gammaln(n-8)-np.log(2)+np.log(p[Y[:9]]).sum()+(n-9)*np.log(f)+np.log(-np.expm1((n-9)*np.log1p(-p[258]/f)))
h={l:np.loadtxt('h'+str(l))/600000 for l in [5,10,15,20,30,60,100]}
h[19]=np.loadtxt('../histogram.csv',delimiter=',',skiprows=1)[:,1]/1e6
if len(open('dist').read())>0:
 a=np.loadtxt('dist')[:,1]
 h[999]=np.r_[np.zeros(258),np.diff(np.r_[0,a])[::-1]]
for sigma in [1.5,0]:
 L=[]
 for lab,p in h.items():
  if lab!=999 and sigma:p=gaussian_filter1d(p,sigma)
  if p[Y].min()==0:continue
  l=ll(p);L.append(l)
  i=l.argmax();ok=n[2*(l[i]-l)<=3.84];print(lab,round(p@np.arange(375),2) if lab!=999 else 248.44,n[i],ok[0],ok[-1],round(l[i],3),round(p[258:].sum(),4),round(1-(1-p[329:].sum())**n[i],4))
 prof=np.max(L,axis=0);ok=n[2*(prof.max()-prof)<=3.84];print('prof',n[prof.argmax()],ok[0],ok[-1])
