exec(open('fit.py').read().split('h={')[0])
a=np.loadtxt('dist')[:,1]
p=np.r_[np.zeros(258),np.diff(np.r_[0,a])[::-1]]
print(Y.mean(),p[Y],sum(p[258:]*np.arange(258,375))/p[258:].sum())
for r in [1,.9,.8,.7,.5]:
 l=ll(p*r);print(r,n[l.argmax()],l.max(),r*248.44+(1-r)*180)
