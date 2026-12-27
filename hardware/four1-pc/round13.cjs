// Run node round13.cjs after python3 build.py in hardware/four1-pc.
// Extract the same table as Chrome. Use only locally built inputs.
const fs=require('node:fs'),z=require('node:zlib')
const b64=fs.readFileSync('Four1-v3.html','utf8').split('type="application/octet-stream">')[1].split('</script>')[0]
const raw=z.inflateSync(Buffer.from(b64,'base64'))
const source=fs.readFileSync('engine.out.js','utf8').replace('if(value>best||',`
 if(value===best&&rank===tie&&key(d.filter((_,j)=>choice>>j&1))!==key(d.filter((_,j)=>action>>j&1)))throw Error('order sensitive tie')
 if(value>best||`)+fs.readFileSync('judge.js','utf8')
function run(){
V=new Float64Array(raw.buffer,raw.byteOffset,raw.length/8)
let m=8+256+4096, u=64
let target=0
for(let [s,k] of [['23231',2],['63536',1],['63236',0],['31142',2]]){
let d=s.split('').map(Number),M=s==='31142'?4096:m,o=oracle(d,M,u,k),a=decide(d,M,u,k)[0]
console.log(s,a,o.optimal,o.q[a],o.best,o.loss(a),o.q[35],o.q[40],o.q[44]);if(M===m)target+=o.loss(a)}
let fact=[1,1,2,6,24,120],next=new Map()
function trans(keep){
 let i=key(keep)
 if(!next.has(i)){let n=5-keep.length;next.set(i,hands.filter(d=>d.length===n).map(d=>[ids.get(key(d)+i)-210,fact[n]/[1,2,3,4,5,6].reduce((a,v)=>a*fact[d.filter(x=>x===v).length],1)/6**n]))}
 return next.get(i)
}
let tab=[0,1,2].map(k=>hands.slice(210).map(d=>{let o=oracle(d,m,u,k),a=decide(d,m,u,k)[0];return [o.loss(a),a<32?trans(d.filter((_,i)=>a>>i&1)):null,a]}))
let ev=[0,0,0],miss=[0,0,0],p=[0,0,0,0],tail=0,all=0,gross=0,firstcase=0,weight=0
function go(k,dist,pr=1,l=0,n=0){
 for(let [i,w] of dist){
 let [x,t,a]=tab[k][i],pw=w*pr,L=l+x,N=n+(x>0)
 ev[k]+=x*pw;if(x)miss[k]+=pw
 if(t)go(k-1,t,pw,L,N)
 else {p[N]+=pw;if(L>=target-1e-8)tail+=pw;if(x&&a===35)gross+=pw*x}
 }}
go(2,trans([]));console.log({target,ev,miss,p,tail,gross,tot:ev.reduce((a,b)=>a+b),start:policy(m,0).start})
console.log('third misses',tab[0].filter(([x])=>x>0).length)
console.log('unique loss', [...new Set(tab[0].map(([x])=>x.toFixed(5)))])
console.log('no 4 or triple',hands.slice(210).filter(d=>!scores(d)[3]&&!scores(d)[8]).length)
if(tab[0].some(([x,t,a],i)=>{const s=scores(hands[210+i]);return ((x>0)!==(!s[3]&&!s[8]))||(x>0&&a!==35)}))throw Error('unexpected error pattern')
}
new Function('raw',source+'\n('+run.toString()+')()')(raw)
