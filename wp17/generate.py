import numpy as np,json
x=np.loadtxt('results',delimiter=',').reshape(4,15,20)[:,::-1]
prices=np.loadtxt('cost')[:,1]
assert np.allclose(x[0,:,1:],np.loadtxt('out',delimiter=',')[::-1])
assert np.all(np.diff(x[:,:,2])>0)
assert np.allclose(x[:3,-1,2],248.4399893779)
assert np.allclose(x[:,:,4:].sum(2),x[:,:,2])
assert np.allclose(x[0,:,1],np.arange(1,16))
names='Ettor Tvåor Treor Fyror Femmor Sexor Par Två_par Tretal Fyrtal Liten_stege Stor_stege Kåk Chans Yatzy Bonus'.replace(' ',';').replace('_',' ').split(';')
s=open('view.tpl').read().replace('DATA',json.dumps(x.tolist())).replace('PRICES',json.dumps(prices.tolist())).replace('LABELS',json.dumps(names))
open('Yatzy-fonster.html','w').write(s)
np.savetxt('fonster.csv',x.reshape(-1,20),delimiter=',',fmt='%.12g',header='variant,N,snitt,sd,'+','.join(names),comments='')
open('test.cjs','w').write('const e={},document={getElementById(id){return e[id]??={selectedIndex:0,value:1}}};'+s.split('<script>')[1].split('</script>')[0]+"""
for(let t=0;t<4;t++)for(let n=1;n<=15;n++)for(let m=0;m<5;m++){e.n.value=n;e.order.selectedIndex=t;e.measure.selectedIndex=m;draw();if(/NaN|undefined/.test(JSON.stringify(e)))throw Error()}
console.log('300 OK')""")
