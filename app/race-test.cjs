const fs=require('fs'),assert=require('node:assert/strict')
const elements={},window={scrollTo(){}},document={getElementById(id){return elements[id]??={addEventListener(){},showModal(){},close(){},scrollIntoView(){}}}}
async function fetch(file){return {ok:true,arrayBuffer:async()=>new Uint8Array(fs.readFileSync('dist/client/'+file)).buffer}}
eval(['engine','race','scores','game'].map(n=>fs.readFileSync('dist/client/'+n+'.js','utf8').split("const connected=")[0]).join('\n')+String.raw`
;(async()=>{
V=new Float64Array(fs.readFileSync('dist/client/values.bin').buffer)
const wait=async()=>{let t=Date.now();while(loading&&Date.now()-t<5000)await new Promise(r=>setImmediate(r));assert(!loading)}
for(let plan of menu.slice(1,9)){
 g={...fresh(),race:{kind:'target',plan,limit:300,used:0,attempt:1,best:0,complete:0}}
 for(let n=15;n>=1;n--){
 await refreshBoard()
 g.r=1;g.a=[6,6,6,6,6];calc()
 assert(options.every(x=>Number.isFinite(x.v)))
 if(n===15){
 let ev=solveTurn(turn.pay,1,true,true)
 console.log(plan,ev,options[0].label)
 if(plan[0]==='t')assert(ev<.005)
 }
 g.scores[15-n]=maxima[15-n];g.r=0;g.a=[]
 }
}
let seed=123456
Math.random=()=>((seed=Math.imul(seed,1664525)+1013904223>>>0)/4294967296)
for(const val of [100,250,500,1000,5000,300,320,340]){
 draft=[300,320,340].includes(val)?1:2;limit=val;g.mode=2;launch();await wait()
 let n=0
 while(!finished()&&n++<20000){
 if(!mask)nextTry();else step()
 await wait()
 assert(left()>=0)
 assert(!g.r||options.length)
 if(race().used>200&&draft===1)break
 }
 console.log(val,n,race().complete,race().best,race().used)
 assert(n<20000)
 if(draft===2)assert(finished())
}
})().catch(e=>{console.error(e);process.exit(1)})
`)
