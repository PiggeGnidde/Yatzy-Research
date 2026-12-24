importScripts('engine.js')
onmessage=({data})=>{
 V=data.V
 let cache=new Map(),sum=0,lo=400,hi=0,k=0,last=0
 for(let i=1;i<=data.n;i++){
 let s=play(cache);sum+=s;lo=Math.min(lo,s);hi=Math.max(hi,s);if(s>=300)k++
 if(i===data.n||performance.now()-last>250){postMessage({i,avg:sum/i,lo,hi,k});last=performance.now()}
 }
}
