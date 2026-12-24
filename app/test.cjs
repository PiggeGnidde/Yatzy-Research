const fs=require('fs')
eval(fs.readFileSync('dist/client/engine.js','utf8')+`
V=new Float64Array(fs.readFileSync('dist/client/values.bin').buffer)
console.log(val(32767,0))
for(let l=0;l<1000;l++){
 let m=1+Math.floor(Math.random()*32767),b=0
 for(let j=0;j<6;j++)if(!(m>>j&1))b+=Math.floor(Math.random()*6)*(j+1)
 let {policy,ev}=evaluate(m,b),a=new Float64Array(462)
 for(let i=210;i<462;i++)a[i]=ev[2][policy[2][i-210]]
 for(let i=209;i>=0;i--)for(let j of edges[i])a[i]+=a[j]/6
 if(Math.abs(a[0]-val(m,b))>1e-9)throw Error([m,b,a[0],val(m,b)])
}
let c=new Map(),s=0,N=Number(process.env.GAMES||10000);for(let i=0;i<N;i++)s+=play(c);console.log(s/N)
`)
