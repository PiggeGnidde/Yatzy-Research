const names='Ettor,Tvåor,Treor,Fyror,Femmor,Sexor,Par,Två par,Tretal,Fyrtal,Liten stege,Stor stege,Kåk,Chans,Yatzy'.split(',')
const hands=[],idx=new Map(),children=[],pts=[],cache=new Map()
function gen(h,n,lo){
 if(!n){idx.set(String(h),hands.length);hands.push(h);return}
 for(let i=lo;i<6;i++){let b=h.slice();b[i]++;gen(b,n-1,i)}
}
for(let n=0;n<6;n++)gen(Array(6).fill(0),n,0)
for(let i=0;i<210;i++)children.push(hands[i].map((_,j)=>{let b=hands[i].slice();b[j]++;return idx.get(String(b))}))
for(let a of hands.slice(210)){
 let s=Array(15).fill(0),sum=0
 a.forEach((v,j)=>{let x=j+1;sum+=(s[j]=x*v);if(v>=2){if(s[6])s[7]=s[6]+2*x;s[6]=2*x}if(v>=3)s[8]=3*x;if(v>=4)s[9]=4*x;if(v==5)s[14]=50})
 if(!s[6]&&sum==15)s[10]=15;if(!s[6]&&sum==20)s[11]=20;if(s[8]&&s[7])s[12]=sum;s[13]=sum;pts.push(s)
}
function edges(st){
 if(cache.has(st))return cache.get(st)
 let m=st>>6,b=st&63,d=new Float64Array(462).fill(-1),row=[],holds=[],prob=new Float64Array(462),out=[]
 for(let j=0;j<15;j++)if(m>>j&1){
  let base=(m^(1<<j))*64
  for(let i=0;i<252;i++){
   let p=pts[i][j],val=p+V[base+(j<6?Math.min(63,b+p):b)]
   if(val>d[i+210]+1e-11){d[i+210]=val;row[i]=j}
  }
 }
 for(let r=0;r<3;r++){
  for(let i=209;i>=0;i--){let x=0;for(let j of children[i])x+=d[j];d[i]=x/6}
  if(r<2){
   let k=hands.map((_,j)=>j);holds.push(k)
   for(let i=0;i<210;i++)for(let j of children[i])if(d[i]>d[j]+1e-12){d[j]=d[i];k[j]=k[i]}
  }
 }
 prob[0]=1
 for(let r=2;r>=0;r--){
  for(let i=0;i<210;i++){let w=prob[i]/6;prob[i]=0;for(let j of children[i])prob[j]+=w}
  if(r)for(let i=210;i<462;i++){let j=holds[r-1][i];if(i!=j){prob[j]+=prob[i];prob[i]=0}}
 }
 let tr=new Float64Array(765)
 row.forEach((j,i)=>tr[j*51+pts[i][j]]+=prob[i+210])
 tr.forEach((w,i)=>{if(w>0){
  let p=i%51,j=Math.floor(i/51),B=j<6?Math.min(63,b+p):b
  out.push({w,j,p,next:(m^(1<<j))*64+B,inc:p+50*(b<63&&B==63)})
 }})
 if(cache.size>12000)cache.clear()
 cache.set(st,out);return out
}
function decode(seq){
 let a=[{s:32767*64,w:1,board:'.'.repeat(15)}],res=[]
 for(let inc of seq){
  let map=new Map(),z=0,last=Array(15).fill(0)
  for(let x of a)for(let e of edges(x.s))if(e.inc==inc){
   let b=x.board.slice(0,e.j)+String.fromCharCode(65+e.p)+x.board.slice(e.j+1)
   if(!map.has(b))map.set(b,{s:e.next,w:0,board:b})
   let w=e.w*x.w;map.get(b).w+=w;z+=w;last[e.j]+=w
  }
  if(!z)throw Error('Omgång '+(res.length+1)+' (+'+inc+') har ingen möjlig fortsättning enligt modellen. Kontrollera bonus och om du angett totaler eller ökningar.')
  a=[...map.values()].sort((x,y)=>y.w-x.w)
  let masks=new Map(),left=Array(15).fill(0),ev=0
  for(let x of a){x.w/=z;let m=x.s>>6;masks.set(m,(masks.get(m)||0)+x.w);ev+=x.w*(V[x.s]-50*((x.s&63)==63));for(let j=0;j<15;j++)if(m>>j&1)left[j]+=x.w}
  let best=[...masks].sort((a,b)=>b[1]-a[1])[0]
  res.push({a,left,last:last.map(w=>w/z),best,ev})
 }
 return res
}
