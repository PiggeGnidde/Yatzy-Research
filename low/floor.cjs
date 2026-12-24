const fs=require('fs'),base='../app/dist/client/'
eval(fs.readFileSync(base+'engine.js','utf8')+`
V=new Float64Array(fs.readFileSync(base+'values.bin').buffer)
let seen=new Set()
function solve(m,b,left){
 if(!m)return left===0?[]:null
 let key=m*65536+b*32+left
 if(seen.has(key))return null
 seen.add(key)
 let rows=new Map()
 for(let i=0;i<252;i++){
 let max=-1,bj,p
 for(let j=0;j<15;j++)if(m>>j&1){
 let x=points[i][j],v=x+val(m^(1<<j),b+(j<6?x:0))
 if(v>max){max=v;bj=j;p=x}
 }
 if(p<=left)rows.set(bj*32+p,[bj,p,i])
 }
 for(let [j,p,i] of rows.values()){
 const a=solve(m^(1<<j),b+(j<6?p:0),left-p)
 if(a){
 let pol=evaluate(m,b).policy
 return [[hands[210+i].join(''),names[j],p,...[2,1].map(r=>hands[pol[r][i]].join(''))],...a]
 }
 }
 return null
}
for(let t of [9,10])console.log(t,solve(32767,0,t),seen.size)
`)
