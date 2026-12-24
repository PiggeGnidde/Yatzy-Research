const fs=require('fs'),assert=require('node:assert/strict')
const elements={},window={scrollTo(){}},document={getElementById(id){return elements[id]??={addEventListener(){},showModal(){},close(){}}}}
const localStorage={getItem(k){return this[k]},setItem(k,v){this[k]=v}}
eval(['engine','race','scores','game'].map(n=>fs.readFileSync('dist/client/'+n+'.js','utf8').split("const connected=")[0]).join('\n')+String.raw`
V=new Float64Array(fs.readFileSync('dist/client/values.bin').buffer)
for(let i=0;i<12;i++){
 g=fresh();g.mode=1;calc();recommend()
 while(mask){
 if(!g.r)step()
 else {let o=options[i===1&&g.r===1?1:0];if(o.j!=null)record(o.j);else rollDice(o)}
 }
 g=JSON.parse(localStorage['optimal-yatzy1']);render();render()
 assert.equal(logs.length,i+1)
 assert.equal(logs[0].n[2],15)
 assert(Math.abs(logs[0].parts.reduce((a,b)=>a+b)-g.loss)<1e-8)
 showScores();assert.match(elements.lbData.innerHTML,/Topp 10/)
}
assert.equal(logs.filter(r=>r.loss<1e-8).length,11)
assert.equal(elements.lbData.innerHTML.split('</table>')[0].split('<tr>').length,12)
drawScores('score')
g=fresh();calc();step();changeMode(1);finishLog(true);assert.equal(logs[0].mode,3);assert(logs[0].aborted)
for(let kind of ['target','blitz']){
 g={...fresh(),mode:1,race:{kind,limit:kind==='target'?320:250,used:0,attempt:1,best:0,complete:0}}
 startLog();g.race.used=250;g.race.complete=1;g.race.best=332;g.scores=maxima.slice();tally();assert(ended());finishLog(false);showScores();assert.match(elements.lbData.innerHTML,/332/)
}
assert.equal(JSON.parse(localStorage[logKey]).length,15)
console.log("Results OK")
`)
