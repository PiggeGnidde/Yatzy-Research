"""Fixed nuisance parameters. Train on positive player IDs and transfer to player zero."""
import numpy as np,sys,csv
from pathlib import Path
from grid9 import curves

def check(raw,v7,v8):
    for c in (0,2,5):
        d=v8 if c else v7
        old=np.loadtxt(d/'grid')
        ix=np.where(np.isclose(old,[.15,0,.006]).all(1))[0][0]
        ref=np.loadtxt(d/(f'raw200_{c}_1' if c else 'raw200'),usecols=ix)
        j=next(j for j,(_,v,g,_) in enumerate(curves()) if v==c and g==0)
        print('max relative discrepancy',c,np.max(abs(raw[:,j]/ref-1)))
        np.testing.assert_allclose(raw[:,j],ref,rtol=1e-8,atol=0)

def run(d,v7,v8):
    m,s=np.loadtxt(v7/'folds',int).T
    raw=np.loadtxt(d/'raw')
    assert raw.shape==(len(m),len(list(curves()))) and np.all(raw>0)
    check(raw,v7,v8)
    l=np.log(raw)
    train=m>0
    names,c,g,paths=map(np.array,zip(*curves()))
    np.testing.assert_allclose(paths,np.loadtxt(d/'grid'))
    options={n:names==n for n in np.unique(names)}
    options['all']=c>=0
    options['nonincreasing']=names!='reverse'
    options['v8']=(g==0)&(c==2)
    def fit(mask,k):return np.where(options[k],l[mask].sum(0),-np.inf).argmax()
    def write(file,labels,records):
        with open(d/(file+'.csv'),'w',newline='') as f:
            w=csv.writer(f);w.writerow(labels.split());w.writerows(records)
    write('profiles','curve cost gamma train transfer',zip(names,c,g,l[train].sum(0),l[~train].sum(0)))
    players=np.unique(m[train])
    rows=[];folds=[];sheets=[];wins=[]
    for k in options:
        i=fit(train,k)
        cv=0
        for p in players:
            j=fit(train&(m!=p),k)
            val=l[m==p,j].sum()
            folds.append([k,p,names[j],c[j],g[j],val])
            cv+=val
        for a in np.unique(s[~train]):
            sheets.append([k,a,l[(s==a)&~train,i].sum()])
        rows.append([k,names[i],c[i],g[i],l[train,i].sum(),cv,l[~train,i].sum()])
    write('scores','class curve cost gamma train playerCV transfer',rows)
    write('folds','class heldPlayer curve cost gamma logL',folds)
    write('transfer','class sheet logL',sheets)
    sheetcv=[]
    rng=np.random.default_rng(726)
    for name,ids in [('pool',train),('family',~train)]+[(f'P{p}',m==p) for p in players]:
        sh=np.unique(s[ids])
        per=np.array([l[ids&(s==a)].sum(0) for a in sh])
        for k in options:
            best=np.where(options[k],per.sum(0)-per,-np.inf).argmax(1)
            pred=per[np.arange(len(sh)),best]
            sheetcv.append([name,k,len(sh),pred.sum()])
        counts=rng.multinomial(len(sh),np.ones(len(sh))/len(sh),size=3000)
        ix=(counts@per).argmax(1)
        for k in ['all','constant','decay','reverse']:
            i=fit(ids,k)
            wins.append([name,k,names[i],c[i],g[i],l[ids,i].sum(),options[k][ix].mean()])
    write('bootstrap','sample class curve cost gamma logL fractionSelected',wins)
    write('sheetcv','sample class sheets logL',sheetcv)
    sim=sorted({fit(train,k) for k in options})
    np.savetxt(d/'simgrid',paths[sim])
    write('simulationKeys','curve cost gamma',[(names[i],c[i],g[i]) for i in sim])
if __name__=='__main__':run(*map(Path,sys.argv[1:]))
