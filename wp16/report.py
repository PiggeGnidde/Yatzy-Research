import csv,json,math,pathlib
D={}
for row in csv.reader(open('out')):
 t=row[0]; a=list(map(float,row[1:]))
 assert len(a)==32 and abs(a[1]-sum(a[17:])-50*a[8])<.15
 assert abs(a[3]-sum(a[17:])-50*a[8])<.00001
 assert abs(a[3]-a[1])<4*a[4]/math.sqrt(a[2])
 a[2]=int(a[2])
 D[t,a[0]]=[t]+a
assert len(D)==24
for (t,v),ev in [(('K',0),248.439989378),(('K',5),326.422517084),(('P',1),298.901530435)]:
 assert abs(D[t,v][2]-ev)<1e-8
with open('resultat.csv','w') as f:
 w=csv.writer(f)
 w.writerow('regel,param,EV,n,MC,sd,antal_arv,antal_sexor_arv,alla_fem,bonus,yatzy,yatzy_sexor,min300,min320,min340,min350,min360,min374,ettor,tvaor,treor,fyror,femmor,sexor,par,tvapar,tretal,fyrtal,liten,stor,kak,chans,yatzypoang'.split(','))
 for t in 'KERP':
  for k in sorted([k for s,k in D if s==t]):w.writerow(D[t,k])
for t in 'ERP':D[t,0]=[t,0]+D['K',0][2:]
for t in 'ER':D[t,5]=[t,5]+D['P',1][2:]
data=[[t,round(5*k,1) if t=='P' else k]+D[t,k][2:] for t in 'KERP' for k in sorted([k for s,k in D if s==t])]
s=open('view.tpl').read().replace('DATA',json.dumps(data))
open('Yatzy-med-minne.html','w').write(s)
open('test.js','w').write('''const elements={measure:{value:2},knob:{value:6}}
const document={getElementById(id){return elements[id]??={}}}
'''+s.split('<script>')[1].split('</script>')[0]+'''
for(sel=0;sel<4;sel++)for(let m of [2,12,14,10,9,6,7])for(let n=0;n<=10;n++){
 elements.knob.value=n;elements.measure.value=m;draw()
 if(/undefined|NaN|Infinity/.test(JSON.stringify(elements)))throw Error()
}
console.log('all views OK')''')
