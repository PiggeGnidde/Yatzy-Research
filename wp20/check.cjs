const fs=require('fs')
eval(fs.readFileSync('app.js','utf8')+`
const V=new Float64Array(fs.readFileSync('values.bin').buffer)
let x=fs.readFileSync('cases','utf8').trim().split('\\n').map(l=>l.split(' ').map(Number))
for(let i=0;i<x.length;i+=15){
 let s=x.slice(i,i+15),r=decode(s.map(a=>a[3]))
 r.forEach(({a,best,ev},i)=>{if(Math.abs(best[1]-s[i][8])>1e-7||Math.abs(a[0].w-s[i][10])>1e-7||a.length!==s[i][13])throw Error(i)})
 if(!i)console.log(r[3].a,r[3].best,r[14].a)
}
`)
