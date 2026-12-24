const names=['Ettor','Tvåor','Treor','Fyror','Femmor','Sexor','Ett par','Två par','Tretal','Fyrtal','Liten stege','Stor stege','Kåk','Chans','Yatzy']
const hands=[],idx=new Map(),edges=[],points=[]
function enumerate(a,n,min){
 if(!n){idx.set(a.join(''),hands.length);hands.push(a);return}
 for(let i=min;i<=6;i++)enumerate([...a,i],n-1,i)
}
for(let n=0;n<=5;n++)enumerate([],n,1)
const id=a=>idx.get(a.slice().sort().join(''))
for(let i=0;i<210;i++)edges.push(Array.from({length:6},(_,j)=>id([...hands[i],j+1])))
for(const a of hands.slice(210)){
 const c=Array(7).fill(0);for(let x of a)c[x]++
 let p=c.slice(1).map((n,j)=>n*(j+1)),sum=p.reduce((x,y)=>x+y)
 let pairs=[6,5,4,3,2,1].filter(x=>c[x]>=2)
 let t=c.findIndex(n=>n>=3),q=c.findIndex(n=>n>=4)
 p.push((pairs[0]||0)*2,pairs.length===2?(pairs[0]+pairs[1])*2:0,Math.max(0,3*t),Math.max(0,4*q),a.join('')==='12345'?15:0,a.join('')==='23456'?20:0,c.includes(3)&&c.includes(2)?sum:0,sum,c.includes(5)?50:0)
 points.push(p)
}
let V
const val=(m,b)=>V[m*64+Math.min(63,b)]
function evaluate(m,b){
 const d=new Float64Array(462),best=new Uint16Array(462),policy=[],ev=[]
 const cats=names.map((_,j)=>j).filter(j=>m>>j&1)
 for(let i=210;i<462;i++){
 let max=-1
 for(const j of cats){
 let p=points[i-210][j],v=p+val(m^(1<<j),b+(j<6?p:0))
 if(v>max){max=v;best[i]=j}
 }
 d[i]=max
 }
 policy.push(best.slice(210));ev.push(d.slice())
 for(let r=1;r<=2;r++){
 for(let i=209;i>=0;i--){
 let e=edges[i];d[i]=(d[e[0]]+d[e[1]]+d[e[2]]+d[e[3]]+d[e[4]]+d[e[5]])/6
 }
 ev.push(d.slice())
 for(let i=0;i<462;i++)best[i]=i
 for(let i=0;i<210;i++)for(let j of edges[i])if(d[i]>d[j]+1e-12){d[j]=d[i];best[j]=best[i]}
 policy.push(best.slice(210))
 }
 return {policy,ev}
}
function play(cache){
 let m=32767,b=0,total=0
 while(m){
 let key=m*64+Math.min(63,b),p=cache.get(key)
 if(!p){p=evaluate(m,b).policy;if(cache.size>24000)cache.clear();cache.set(key,p)}
 let h=0
 for(let r=2;r>=0;r--){
 while(h<210)h=edges[h][Math.floor(Math.random()*6)]
 let j=p[r][h-210]
 if(!r){let s=points[h-210][j];total+=s;if(j<6)b+=s;m^=1<<j}
 else h=j
 }
 }
 return total+(b>=63?50:0)
}
