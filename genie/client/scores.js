const tracker=()=>race()||g
const ended=()=>race()?finished():!mask
let logKey='optimal-yatzy-results-v1'
let logs=[],storageIssue=false
try{logs=JSON.parse(localStorage.getItem(logKey)||'[]');if(!Array.isArray(logs))throw Error()}catch{logs=[];storageIssue=true}
function startLog(){
 const s=tracker()
 if(s.log)return
 const old=race()?s.used>0:g.r>0||mask!==32767
 s.log={id:Date.now()+'-'+(globalThis.crypto?.randomUUID?.()||performance.now()),mode:old?3:g.mode,
   kind:race()?s.limit:0,parts:[0,0,0],n:[0,0,0],best:[0,0,0]}
}
function noteDecision(o,cost){
 startLog()
 if(race())return
 const a=g.log,k=o.j!=null?2:g.r-1
 a.parts[k]+=cost;a.n[k]++
 if(cost<1e-9)a.best[k]++
 if(cost>1e-9&&cost>(a.worst?.cost||0))a.worst={dice:g.a.join(' '),round:16-remaining(mask),roll:g.r,cost,own:o.label,opt:options[0].label}
}
function finishLog(aborted){
 const s=tracker(),a=s.log
 if(!a||a.done)return
 a.done=true
 if(storageIssue===false)try{
 const latest=JSON.parse(localStorage.getItem(logKey)||'[]')
 if(Array.isArray(latest))logs=[...new Map([...latest,...logs].map(r=>[r.id,r])).values()].sort((a,b)=>b.date-a.date)
 }catch{storageIssue=true}
 if(logs.some(l=>l.id===a.id))return
 logs.unshift({...a,date:Date.now(),aborted,score:race()?s.best:pointsNow(),loss:g.loss,luck:g.luck,used:s.used,tries:s.attempt,complete:s.complete})
 logs.length=Math.min(2000,logs.length)
 if(!storageIssue)try{localStorage.setItem(logKey,JSON.stringify(logs))}catch{storageIssue=true}
 if(typeof upload==='function'){if(owner)upload();else if(storageIssue)guestStatus()}
}
const escScore=x=>String(x).replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;')
function showScores(){
 if(timer){pause();render()}
 showFilters();$('leader').showModal();$('leader').scrollTop=0
}
function showFilters(){
 const current=race()?.limit||0
 const chosen=logs.some(r=>r.kind===current&&!r.aborted)?current:logs.find(r=>!r.aborted)?.kind??current
 $('lbGame').innerHTML=budgets.flatMap((list,i)=>list.map(x=>'<option value="'+x+'">'+games[i]+(i===1?' · '+x+' p':i===2?' · '+x+' kast':'')+' ('+logs.filter(r=>r.kind===x&&!r.aborted).length+')</option>')).join('')
 $('lbGame').value=chosen
 chooseGroup()
}
function chooseGroup(){
 const rows=logs.filter(l=>l.kind===+$('lbGame').value&&!l.aborted)
 const mode=tracker().log?.mode??g.mode
 $('lbMode').innerHTML=[...modeNames,'Blandat'].map((n,i)=>'<option value="'+i+'">'+n+' ('+rows.filter(r=>r.mode===i).length+')</option>').join('')
 $('lbMode').value=rows.some(l=>l.mode===mode)?mode:rows[0]?.mode??mode
 drawScores()
}
function odds(score){
 const p=bellmanCDF[score]
 if(!p)return 'utanför Bellmans utfall'
 if(p>=.01)return (p*100).toLocaleString('sv-SE',{maximumFractionDigits:2})+' %'
 return '1 på '+(1/p).toLocaleString('sv-SE',{maximumSignificantDigits:3,notation:p<1e-8?'scientific':'standard'})
}
function drawScores(sort){
 const kind=+$('lbGame').value,mode=+$('lbMode').value,target=budgets[1].includes(kind)
 const all=logs.filter(l=>l.kind===kind&&l.mode===mode),rows=all.filter(l=>!l.aborted),n=rows.length
 const avg=f=>rows.reduce((s,r)=>s+f(r),0)/n
 const loss=!kind&&(sort?sort==='loss':mode===1)
 const group=kind?'sessioner':'partier'
 let html='<p>'+n+' klara '+group+' · '+(all.length-n)+' avbrutna</p>'
 if(!n)html+='<h3>Här hamnar dina resultat</h3><p>Spela klart i valt läge för att få din första placering.</p>'
 else{
 const cards=kind?[[target?'Kast i snitt':'Bästa poäng',target?fmt(avg(r=>r.used)):Math.max(...rows.map(r=>r.score))],['Snittpoäng',fmt(avg(r=>r.score))],['Försök i snitt',fmt(avg(r=>r.tries))]]:[['Snittpoäng',fmt(avg(r=>r.score))],['Snittförlust',fmt(avg(r=>r.loss))],['Under 5 p',rows.filter(r=>r.loss<5).length+'/'+n]]
 html+='<div class="metrics">'+cards.map(([k,v])=>'<div>'+k+'<b>'+v+'</b></div>').join('')+'</div>'
 if(!kind){
 let recent=rows.slice(0,10)
 html+='<p>Beslutsförlust, senaste '+recent.length+' i snitt <b>'+fmt(recent.reduce((s,r)=>s+r.loss,0)/recent.length)+' p</b></p>'
 const active=sort||(loss?'loss':'score')
 html+='<div class="filters">'+[['loss','Lägst förlust'],['score','Högst poäng'],['bad','Otursligan']].map(([key,t])=>`<button aria-pressed="${key==='bad'?['bad','luck','one','five'].includes(active):active===key}" onclick="drawScores('${key}')">${t}</button>`).join('')+'</div>'

 }
 const table=(headers,body)=>'<table><thead><tr>'+headers.map(t=>'<th>'+t+'</th>').join('')+'</tr></thead><tbody>'+body.map(row=>'<tr>'+row.map(t=>'<td>'+escScore(t)+'</td>').join('')+'</tr>').join('')+'</tbody></table>'
 if(!kind&&['bad','luck','one','five'].includes(sort)){
 const limit=sort==='one'?1:sort==='five'?5:Infinity
 const games=rows.filter(r=>r.loss<limit).sort((a,b)=>sort==='luck'?a.luck-b.luck:a.score-b.score||a.loss-b.loss).slice(0,10)
 html+='<h3>Otursligan</h3><div class="filters bad">'+[['bad','Lägst poäng'],['luck','Mest otur'],['one','Förlust < 1'],['five','Förlust < 5']].map(([key,t])=>`<button aria-pressed="${sort===key}" onclick="drawScores('${key}')">${t}</button>`).join('')+'</div>'
 if(!games.length)html+='<p>Inga partier med så låg beslutsförlust ännu.</p>'
 else{
 html+=table(['#','Poäng','Tur','Förlust','Bellman ≤'],games.map((r,i)=>[i+1,r.score,fmt(r.luck),fmt(r.loss),odds(r.score)]))
 html+='<p>Första plats · '+new Date(games[0].date).toLocaleDateString('sv-SE')+'</p>'
 }
 html+='<p>Tur är förändringen i prognos från själva kasten. Mest otur sorterar på lägst tur. Övriga listor sorterar på lägst slutpoäng.</p><p>Bellman ≤ visar sannolikheten att en optimal spelare får samma poäng eller lägre. Jämförelsen gäller slutpoängen oavsett dina beslut.</p>'
 }else{
 const top=rows.slice().sort((a,b)=>target?a.used-b.used:loss?a.loss-b.loss:b.score-a.score).slice(0,10)
 html+='<h3>Topp 10'+(kind?target?' · minst antal kast':' · högsta rekord':'')+'</h3>'+table(['#','Datum','Poäng',kind?target?'Kast':'Försök':'Förlust'],top.map((r,i)=>[i+1,new Date(r.date).toLocaleDateString('sv-SE'),r.score,kind?target?r.used:r.tries:fmt(r.loss)]))
 }
 if(!kind){
 const detail=rows.filter(r=>!r.summary)
 if(detail.length<n)html+='<p>'+ (n-detail.length)+' återställda resultat saknar detaljer och ingår bara i poäng- och förluststatistiken.</p>'
 if(detail.length)html+='<h3>Var tappar jag poäng?</h3>'+table(['Beslut','Antal','Optimala','p/parti'],['Omslag 1','Omslag 2','Radval'].map((t,i)=>{
 const sum=k=>detail.reduce((s,r)=>s+r[k][i],0),m=sum('n')
 return [t,m,m?Math.round(100*sum('best')/m)+' %':'–',fmt(sum('parts')/detail.length)]
 }))
 html+='<p>Radval räknas vid alla slag. Förlusten mäts i förväntade poäng. Lägre är bättre.</p>'
 const w=rows[0].worst
 if(w)html+='<h3>Dyraste valet i senaste partiet</h3><p>Omgång '+escScore(w.round)+' · slag '+escScore(w.roll)+' · <b>'+fmt(w.cost)+' p</b></p><strong class="hand">'+escScore(w.dice)+'</strong><p>Du valde att '+escScore(w.own.toLowerCase())+'. Bäst var att '+escScore(w.opt.toLowerCase())+'.</p>'
 }else html+='<p>Varje session räknas en gång med sitt bästa färdigspelade parti. Omstarter ingår i antalet försök.</p>'
 }
 $('lbData').innerHTML=html+'<p class="footnote">'+'De senaste 2 000 spelen visas. Lägesbyte under spel ger Blandat. Avbrutna spel ingår inte i snitt eller topplista.</p>'
}
