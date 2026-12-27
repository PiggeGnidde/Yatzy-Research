// State index = 64 * mask of open rows + points still needed for bonus.
let V,cache,timeline
const hands=[],ids=new Map(),key=d=>d.reduce((a,f)=>a+6**(f-1),0)
function universe(d=[],lo=1){
 hands.push(d);if(d.length<5)for(let f=lo;f<=6;f++)universe([...d,f],f)
}
universe();hands.sort((a,b)=>a.length-b.length)
hands.forEach((d,i)=>ids.set(key(d),i))
const upperNext=hands.slice(0,210).map(d=>Array.from({length:6},(_,i)=>ids.get(key([...d,i+1]))))
const full=hands.slice(210).map(d=>({s:scores(d),holds:[...new Set(Array.from({length:31},(_,a)=>ids.get(key(d.filter((_,i)=>a>>i&1)))))]}))
function average(values){
 const v=Float64Array.from(values)
 for(let i=209;i>=0;i--){let x=0;for(let j of upperNext[i])x+=v[j];v[i]=x/6}
 return v
}
function policy(m,r){
 if(cache?.m===m&&cache.r===r)return cache
 let write=full.map(({s})=>s.map((points,i)=>{
  if(!(m>>i&1))return -Infinity
  const rest=i<6?Math.max(0,r-points):r
  return points+(r&&!rest?50:0)+V[64*(m^(1<<i))+rest]
 }))
 let values=new Float64Array(462)
 write.forEach((row,i)=>values[210+i]=Math.max(...row))
 let draws=[null]
 for(let left=1;left<=2;left++){
  const prev=average(values);draws.push(prev)
  full.forEach(({holds},i)=>{let x=Math.max(...write[i]);for(let a of holds)x=Math.max(x,prev[a]);values[210+i]=x})
 }
 const start=average(values)[0]
 if(Math.abs(start-V[64*m+r])>1e-8)throw Error('Bellman-tabellen stämmer inte med spelets regler')
 return cache={m,r,write,draws,start}
}
function oracle(d,m,u,left){
 let {write,draws}=policy(m,Math.max(0,63-u)),q=Array(32).fill(-Infinity).concat(write[ids.get(key(d))-210])
 if(left)for(let a=0;a<31;a++)q[a]=draws[left][ids.get(key(d.filter((_,j)=>a>>j&1)))]
 const best=Math.max(...q),loss=a=>best-q[a]<1e-9?0:best-q[a]
 return {q,loss,best,optimal:q.findIndex(x=>best-x<1e-9)}
}
function label(d,a){
 if(a>=32){let p=scores(d)[a-32];return p?names[a-32]+' +'+p:'Stryk '+names[a-32]}
 return a?'Spara '+d.filter((v,j)=>a>>j&1).join(' '):'Kasta om alla'
}
function assess(a,who){
 const h=historyRows[num-1],d=h.d
 const m=mask(),u=up(),left=3-num,ai=decide(d,m,u,left)[0],o=oracle(d,m,u,left)
 const optimal=o.loss(a)===0?a:o.loss(ai)===0?ai:o.optimal
 h.report={who,move:label(d,a),bot:label(d,ai),opt:label(d,optimal),loss:o.loss(a),shadow:o.loss(ai),round:16-board.filter(v=>v===null).length,cast:num,d:d.join(''),hint:!!h.hint}
}
const reports=()=>[...timeline,...historyRows.map(h=>h.report).filter(Boolean)]
const fmt=x=>x===0?'0,000':x<.0005?'&lt;0,001':x.toFixed(3).replace('.',',')
function compareLine(name,move,n){return '<div class="entry"><strong>'+name+'</strong><span>'+move+'</span><em class="'+(n?'loss':'ok')+'">'+fmt(n)+'</em></div>'}
function comparison(r){
 return (r.who==='Du'?compareLine(r.hint?'Du*':'Du',r.move,r.loss):'')+compareLine('Four1',r.bot,r.shadow)+compareLine('Bellman',r.opt,0)
}
function updateJudge(){
 let all=reports(),human=all.filter(r=>r.who==='Du'),aiOnly=all.filter(r=>r.who!=='Du')
 let loss=a=>a.reduce((s,r)=>s+r.loss,0),same=human.reduce((s,r)=>s+r.shadow,0)
 $('summary').innerHTML='<div>Spelade drag<b>'+fmt(loss(all))+' p</b></div><div>Four1 på samma lägen<b>'+fmt(same+loss(aiOnly))+' p</b></div>'
 $('duel').innerHTML=human.length?'Dina '+human.length+' beslut · Du <b>'+fmt(loss(human))+'</b> &nbsp; Four1 <b>'+fmt(same)+'</b>':'Inga egna beslut ännu'
 if($('history').open)drawHistory()
}
function drawHistory(){
 const groups=new Map()
 for(const r of reports()){if(!groups.has(r.round))groups.set(r.round,[]);groups.get(r.round).push(r)}
 $('review').innerHTML=[...groups].reverse().map(([n,g])=>{
  const total=k=>fmt(g.reduce((s,r)=>s+r[k],0))
  return '<div class="past"><b>Omgång '+n+'</b> · Spelat '+total('loss')+' p · Four1 '+total('shadow')+' p'+g.map(r=>'<p>Kast '+r.cast+' · '+r.d.split('').join(' ')+'</p>'+comparison(r)).join('')+'</div>'
 }).join('')||'Inga beslut ännu.'
}
async function boot(){
 try{
  const packed=Uint8Array.from(atob($('values').textContent.trim()),v=>v.charCodeAt(0))
  const stream=new Blob([packed]).stream().pipeThrough(new DecompressionStream('deflate'))
  V=new Float64Array(await new Response(stream).arrayBuffer())
  if(V.length!==2097152||Math.abs(policy(32767,63).start-248.439989378)>1e-8)throw Error('Ogiltig tabell')
  fresh();$('loading').remove();document.querySelector('main').hidden=false
 }catch(err){$('loading').textContent='Kunde inte läsa Bellman-tabellen. Öppna den nedladdade filen i en aktuell Chrome. '+err.message}
}
