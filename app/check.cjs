const fs=require('fs')
const elements={}
const window={scrollTo(){}},document={getElementById(id){return elements[id]??={addEventListener(){}}}}
eval(fs.readFileSync('dist/client/engine.js','utf8')+fs.readFileSync('dist/client/race.js','utf8')+fs.readFileSync('dist/client/scores.js','utf8')+fs.readFileSync('dist/client/game.js','utf8').split("const connected=")[0]+String.raw`
V=new Float64Array(fs.readFileSync('dist/client/values.bin').buffer)
const assert=require('node:assert/strict')
g=fresh();g.mode=1;g.r=3;g.a=[4,4,4,6,1];g.scores[3]=12;g.scores[14]=0
calc();recommend();render()
const row=j=>elements.card.innerHTML.match(/<button.*?<\/button>/g)[j]
assert.match(row(3),/filled.*disabled.*Fyror, Tagen, 12 poäng.*<svg.*<b>12</)
assert.match(row(14),/crossed.*disabled.*Yatzy, Struken.*<b>–</)
assert.match(row(8),/possible.*data-score-row="8".*Tretal, Valbar, 12 poäng.*<b>12</)
assert.match(row(1),/possible.*Tvåor, Valbar, 0 poäng.*<b>0</)
assert.equal(elements.score.textContent,'12 p')
record(8)
assert.match(row(1),/free.*Tvåor, Ledig.*<b><\/b>/)
assert.equal(elements.score.textContent,'24 p')
console.log('Scorecard OK')
const random=Math.random
for(const mode of [0,1]){
 for(const switchToSix of [false,true]){
  const dice=[5,5,2,1,3,...(switchToSix?[6,6,6]:[4,1,5]),2,3]
  Math.random=()=> (dice.shift()-.5)/6
  g=fresh();g.mode=mode;calc();recommend();step()
  choose(3);step()
  assert.equal(held,3)
  assert.deepEqual(g.a,switchToSix?[5,5,6,6,6]:[5,5,4,1,5])
  if(switchToSix)for(let i=0;i<5;i++)choose(held^(1<<i))
  else choose(held^16)
  assert.equal(held,switchToSix?28:19)
  step()
  assert.deepEqual(g.a,switchToSix?[2,3,6,6,6]:[5,5,2,3,5])
  record(0);assert.equal(held,0)
 }
}
g=fresh();g.mode=1;g.a=[5,5,2,1,3];g.r=1;calc();choose(2)
Math.random=()=>0;step()
assert.deepEqual(g.a,[1,5,1,1,1]);assert.equal(held,2)
Math.random=random
console.log('Hold, release and duplicate dice OK')
for(let t=0;t<100;t++){
 g=fresh();g.mode=2;calc();recommend()
 while(mask){
 if(t%2&&g.r){
 let o=options[Math.floor(Math.random()*options.length)]
 if(o.j!==undefined)record(o.j);else rollDice(o)
 }else step()
 if(Math.abs(forecast-(V[32767*64]+g.luck-g.loss))>1e-8)throw Error('balance')
 }
 if(t%2===0&&g.loss>1e-8)throw Error('oracle')
}
console.log('100 games OK')
`)
