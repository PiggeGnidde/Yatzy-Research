import {DatabaseSync} from 'node:sqlite'
import worker from './dist/server/index.js'
import {readFileSync as read} from 'node:fs'
import assert from 'node:assert/strict'
import vm from 'node:vm'
const db=new DatabaseSync(':memory:')
db.exec(read('drizzle/0000_results.sql','utf8'))
const env={DB:{prepare(q){const stmt=db.prepare(q);return {bind(...args){return {all:()=>({results:stmt.all(...args)}),run:()=>stmt.run(...args)}}}},batch(stmts){stmts.forEach(s=>s.run())}}}
function browser(user,cache={}){
 const ui={}
 const box=vm.createContext({location:{hash:''},history:{replaceState(){}},clearTimeout,setTimeout,window:{addEventListener(){},scrollTo(){}},AbortSignal,crypto,document:{getElementById(k){return ui[k]??={addEventListener(){},showModal(){},close(){}}}},localStorage:{getItem:k=>cache[k],setItem:(k,v)=>cache[k]=v},fetch:(path,opt={})=>worker.fetch(new Request('https://example.org'+path,{...opt,headers:{...opt.headers,...(user?{'oai-authenticated-user-id':user}:{})}}),env)})
 const run=x=>vm.runInContext(x,box)
 for(const name of ['engine','race','scores','sync','odds','game'])run(read('dist/client/'+name+'.js','utf8').split('const connected=')[0])
 box.bin=read('dist/client/values.bin').buffer
 run('V=new Float64Array(bin);g=fresh();g.mode=1;calc()')
 return run
}
const wait=async b=>{while(b('busy'))await new Promise(r=>setImmediate(r))}
const game='while(mask){if(!g.r)step();else if(options[0].j!=null)record(options[0].j);else rollDice(options[0])}'
let cache={}
let guest=browser('',cache)
await guest('connectScores()');guest(game)
assert.equal(guest('logs.length'),1)
let a=browser('test1',cache);await a('connectScores()');assert.equal(a('logs.length'),0)
a('importScores()');await wait(a);a(game);await wait(a)
assert.equal(a('remote.size'),2)
let b=browser('test1');await b('connectScores()');assert.equal(b('logs.length'),2)
b('showScores()')
for(const k of ['bad','luck','one','five'])assert.match(b("drawScores('"+k+"');$('lbData').innerHTML"),/Bellman ≤/)
assert.equal(b('odds(90)'),'1 på 1 000 000')
let c=browser('test2');await c('connectScores()');assert.equal(c('logs.length'),0)
assert.equal((await guest("fetch('/api/results')")).status,401)
assert.equal((await c("fetch('/api/results',{method:'POST'})")).status,403)
a('remote.clear();upload()');await wait(a)
assert.equal(db.prepare('select count(*) n from results').get().n,2)
console.log("Guest, import, cloud restore, deduplication, separate accounts and bad luck OK")
const mobile=browser('three-games')
await mobile('connectScores()')
for(const mode of [2,2]){
 mobile('g=fresh();g.mode='+mode+';calc();recommend();while(mask)step()')
 await wait(mobile)
}
assert.equal(mobile('remote.size'),2)
mobile(`const onlineFetch=fetch
let failed=0
fetch=(path,opt)=>{if(opt.method==='POST'&&!failed++)return Promise.resolve({status:503,ok:false});return onlineFetch(path,opt)}
g=fresh();g.mode=1;calc();recommend()
while(mask){
 if(!g.r){step();continue}
 let pick=options[g.r===1?1:0]
 if(pick.j!=null)record(pick.j);else rollDice(pick)
}`)
await wait(mobile)
assert.equal(mobile('waiting().length'),1)
assert.match(mobile("$('saveStatus').innerHTML"),/503/)
await new Promise(r=>setTimeout(r,2200))
await wait(mobile)
assert.equal(mobile('remote.size'),3)
const cold=browser('three-games')
await cold('connectScores()')
assert.equal(cold('logs.filter(l=>l.mode===2).length'),2)
assert.equal(cold('logs.filter(l=>l.mode===1&&l.worst).length'),1)
cold("location.hash='#coach=2026-12-23,207,967';restoreOffer()")
await cold("$('restoreYes').onclick()")
await wait(cold)
assert.equal(cold("logs.filter(l=>l.score===207&&l.loss===9.67&&l.luck===-31.77).length"),1)
cold("restoreOffer()")
assert.equal(cold("$('restoreYes').hidden"),true)
cold(`const savedFetch=fetch;fetch=(p,o)=>o.method==='POST'?Promise.resolve({status:200,ok:true,json:async()=>({ok:true})}):savedFetch(p,o);g=fresh();calc();recommend();while(mask)step()`)
await wait(cold)
assert.equal(cold('waiting().length'),1)
assert.match(cold("$('saveStatus').innerHTML"),/inte bekräftat/)
cold('fetch=savedFetch;retryScores()')
await wait(cold)
assert.equal(cold('waiting().length'),0)
console.log('Two Autopilot + Coach, 503, auto retry, cold restart, recovery link, false OK + manual retry: OK')
