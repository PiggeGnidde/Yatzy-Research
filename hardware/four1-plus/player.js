const modeBits=()=>+$('end4').checked+2*$('hold').checked+4*$('res').checked
function forestValue(m,mask,r,u,wr,c,first,rolls,n,k,l,f,g,s,hits,tot,rows,ww,mar,score){
 let x=[...m,...bits(r,6),...u.slice(1).flatMap(y=>bits(y,3)),first,...bits(wr?c:0,4),wr,...bits(wr&&c<6?u[c+1]:0,3),
 n===0,n===1,n===2,n===3,n===4,k===1,k===2,k===3,k===4,k===n,l===1,l===2,f===1,f===2,f===3,f===4,f===5,f===6,g>=4,s>=12,s>=16,s>=20,hits===0,hits===1,hits>=3,tot>=9,f&&m[f-1],rows<=3,rows<=5,rows<=8,rows<=11,r===0,r>5*ww,mar<0,mar< -4,mar>6,wr&&c<6,rolls===0,wr&&!score[c],n===k+l,k===2&&l===2,s>=4*n,n&&s>=5*n,!(mask&63),r<7,r<=12,r<=18,r<=30]
 let v=0
 for(let b=0;b<3072;b+=64){
  let j=1;while(j<32)j=j*2+Number(x[rf[b+j]])
  v+=(rf[b+j]<<24)>>23
 }
 return v
}
const decoded=pack.map(v=>Array.from({length:5},(_,i)=>(v>>(3*i))&7).filter(Boolean))
const ps=decoded.map(scores)
function player(d,m,u,left,mode=modeBits()){
 let rows=[],possible=u,addr=0
 for(let i=0;i<15;i++)if(m>>i&1){
  rows.push(i);if(i<6)possible+=5*(1+i)
  let c=1;for(let j=1;j<=rows.length;j++)c=c*(i-j+1)/j
  addr+=c
 }
 if(!(mode&(left?2:1))||rows.length>4||(u<63&&possible>=63))return [...decide(d,m,u,left,mode&4),mode&4?'Residual':'Four1']
 let word=cont[addr+[0,0,15,120,575][rows.length]]
 const value=(s,j)=>((word>>>(8*j))&255)+8*s[rows[j]]
 const sc=scores(d)
 let a,best=-1
 rows.forEach((i,j)=>{let v=64*value(sc,j);if(v>best){best=v;a=32+i}})
 if(!left)return [a,best,'End4']
 let v=new Int32Array(462)
 for(let i=210;i<462;i++)for(let j=0;j<rows.length;j++)v[i]=Math.max(v[i],64*value(ps[i],j))
 for(let turn=0;turn<left;turn++){
  for(let i=209;i>=0;i--){
   let sum=3;for(let f=0;f<6;f++)sum+=v[edges[8*i+f]]
   v[i]=Math.floor(sum/6)
  }
  if(!turn&&left===2)for(let i=0;i<210;i++)for(let f=0;f<6;f++){let j=edges[8*i+f];v[j]=Math.max(v[j],v[i])}
 }
 for(let i=0;i<210;i++)if(v[i]>best){
  let mask=0,ok=true
  for(let face of decoded[i]){let j=d.findIndex((f,q)=>face===f&&!(mask>>q&1));if(j<0){ok=false;break}mask|=1<<j}
  if(ok){a=mask;best=v[i]}
 }
 return [a,best,'End4-Hold']
}
