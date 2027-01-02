"""One veto, one exceptional situation, no permanently irrelevant math offers."""
import numpy as np
import matplotlib.pyplot as plt
plt.rcParams.update({'svg.fonttype':'none','font.family':'DejaVu Sans','font.size':11,'svg.hashsalt':'WP4'})
fig,ax=plt.subplots(figsize=(9,4.7))
x=np.geomspace(10,100000,500)
q=1/x
rates=np.arange(31)/30
paid=np.r_[0,np.cumsum(np.arange(.005,.305,.01))]/30
benefit=np.outer((1-q-.025)/7,rates)
veto=(benefit-np.outer(1-q,paid)).max(1)/3
shared=(benefit-paid).max(1)/3
limit=veto-shared
ax.fill_between(x,limit,1e-2,color='#fbeedb')
ax.fill_between(x,1e-8,limit,color='#d9f1ed')
ax.loglog(x,limit,color='#203653',lw=2)
ax.scatter(20000,5.4444444444e-7,s=45,color='#203653')
ax.annotate('1 in 20,000 offers',(20000,5.4444444444e-7),xytext=(1400,6e-8),arrowprops={'arrowstyle':'->'})
ax.text(650,3e-4,'General rule wins · keeps asking',color='#894404',weight='bold')
ax.text(19,2.4e-7,'Veto wins · abstains',color='#126659',weight='bold')
ax.set(xlim=(10,1e5),ylim=(1e-8,1e-2),xlabel='One isolated last-day opportunity per N offers',ylabel='Cost of a veto per offer')
ax.set_title('The rarer the last day, the less a special rule is worth',loc='left',pad=15,weight='bold',color='#203653',fontsize=15)
ax.minorticks_off()
ax.grid(alpha=.22)
fig.tight_layout()
fig.savefig('veto.svg',metadata={'Date':None})
