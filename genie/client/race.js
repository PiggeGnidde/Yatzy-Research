// Fixed targets and the WP13 policy over complete attempts.
const menu=['mean','t300','t320','t340','x287','x300','x313','x322','x332','p1','p2','p4','p7']
const rewards={t300:200.11524,t320:561.80656,t340:7916.41557,x287:8,x300:16,x313:40,x322:100,x332:500}
const maxima=[5,10,15,20,25,30,12,22,18,24,15,20,28,30,50]
const remaining=m=>m.toString(2).split('1').length-1
const race=()=>g.race, blitz=()=>race()?.kind==='blitz'
const left=()=>blitz()?race().limit-race().used:Infinity
const hunt=()=>!!rewards[race()?.plan]
const pointsNow=()=>total+(b>=63?50:0)
const finished=()=>!!race()&&(blitz()?left()<(mask?remaining(mask)-(g.r?1:0):15):!mask&&pointsNow()>=race().limit)
const bank=new Map()
let loading=false,epoch=0,table,turn,menuData
async function binary(key){
 const response=await fetch(key+'.bin')
 if(!response.ok)throw Error(key)
 let buf=await response.arrayBuffer()
 if(new Uint8Array(buf)[0]===31&&new Uint8Array(buf)[1]===139)
 buf=await new Response(new Blob([buf]).stream().pipeThrough(new DecompressionStream('gzip'))).arrayBuffer()
 return buf
}
function unpack(buf){
 const n=new Uint32Array(buf,0,1)[0],keys=new Uint32Array(buf,4,n),len=new Uint32Array(buf,4+4*n,n),data=new Uint16Array(buf,4+8*n)
 let pos=0
 for(let i=0;i<n;i++){
 let end=pos+len[i];len[i]=pos
 for(let j=pos+1;j<end;j++)data[j]+=data[j-1]
 pos=end
 }
 if(pos!==data.length)throw Error('Table')
 const read=key=>{
 let lo=0,hi=n
 while(lo<hi){let mid=(lo+hi)>>1;if(keys[mid]<=key)lo=mid+1;else hi=mid}
 if(!lo)return 0
 let j=len[lo-1]+key-keys[lo-1]
 return j<(lo===n?data.length:len[lo])?Math.expm1(data[j]/6500):0
 }
 read.byteLength=buf.byteLength;return read
}
async function loadPlan(s,rows){
 if(!s.plan){
 if(s.kind==='blitz'){
 if(!menuData)menuData=new Uint8Array(await binary('menu'))
 s.plan=menu[menuData[(s.limit-s.used)*375+s.best]]
 }else s.plan='t'+s.limit
 }
 let k=s.plan
 if(s.kind==='blitz'&&s.limit-s.used<15&&rewards[k])return null
 if(k==='mean'||!rows)return null
 if(rewards[k]){
 if(rows<=2)return ()=>0
 k+='-'+(rows%2?rows-1:rows-2)
 }
 if(!bank.has(k)){
 const buf=await binary(k)
 bank.set(k,k[0]==='p'?new Int16Array(buf):unpack(buf))
 while(bank.size>1&&[...bank.values()].reduce((s,t)=>s+t.byteLength,0)>42000000)bank.delete(bank.keys().next().value)
 }
 const t=bank.get(k);bank.delete(k);bank.set(k,t);return t
}
// Fixed row payoff, then up to two rerolls with optional early scoring.
function solveTurn(pay,cost,drop,root=false){
 const d=new Float64Array(462),ev=[null],row=Array(15)
 for(let i=210;i<462;i++)d[i]=drop?0:-Infinity
 for(let j=0;j<15;j++)if(pay[j]){
 const a=pay[j]
 for(let i=210;i<462;i++)d[i]=Math.max(d[i],a[points[i-210][j]])
 }
 for(let r=1;r<=(root?3:2);r++){
 for(let i=209;i>=0;i--){
 let e=edges[i];d[i]=(d[e[0]]+d[e[1]]+d[e[2]]+d[e[3]]+d[e[4]]+d[e[5]])/6
 }
 if(r===3)return Math.max(0,d[0]-cost)
 for(let i=0;i<210;i++)d[i]-=cost
 ev.push(d.slice(0,210))
 for(let i=0;i<210;i++)for(let j of edges[i])if(d[i]>d[j])d[j]=d[i]
 }
 return {ev,pay}
}
const possible=maxima.map((_,j)=>[...new Set(points.map(p=>p[j]))])
function raceTurn(){
 const plan=race().plan,R=rewards[plan],goal=+plan.slice(1)+(plan[0]==='x'?1:0)
 const price=R?1:plan==='mean'?0:+plan.slice(1)
 const gap=374-goal-g.scores.reduce((a,s,j)=>a+(s==null?0:maxima[j]-s),0)
 const upper=42-g.scores.slice(0,6).reduce((a,s,j)=>a+(s==null?0:maxima[j]-s),0)
 function build(m,G,U,nested){
 const pay=[]
 for(let j=0;j<15;j++)if(m>>j&1){
 let a=pay[j]=[],next=m^(1<<j)
 for(let s of possible[j]){
 if(!R){
 let h=b+(j<6?s:0)
 a[s]=s+(price?table[next*64+Math.min(63,h)]/100:val(next,h))
 }else{
 let loss=maxima[j]-s,D=G-loss,H=U-(j<6?loss:0)
 if(D<0||H<0)a[s]=0
 else if(!next)a[s]=R*(plan[0]==='x'?D+1:1)
 else if(remaining(next)%2===0)a[s]=table(next*4096+Math.max(0,D-H)*64+Math.min(H,D))
 else a[s]=build(next,D,H,true)
 }
 }
 }
 return solveTurn(pay,price,!!R,nested)
 }
 return build(mask,gap,upper,false)
}
function raceOptions(){
 if(!g.r)return
 turn??=raceTurn()
 const p=points[id(g.a)-210]
 if(hunt())options.push({drop:true,v:0,label:'Börja om'})
 for(let j=0;j<15;j++)if(mask>>j&1)options.push({j,p:p[j],v:turn.pay[j][p[j]],label:(p[j]?'Skriv ':'Stryk ')+names[j].toLowerCase()})
 if(g.r<3&&left()>=remaining(mask)){
 const seen=new Set()
 for(let k=0;k<31;k++){
 let h=id(g.a.filter((_,t)=>k>>t&1))
 if(seen.has(h))continue
 seen.add(h)
 options.push({k,h,v:turn.ev[3-g.r][h],label:h?'Behåll '+hands[h].join(', '):'Slå om alla'})
 }
 }
 options.sort((x,y)=>Math.abs(y.v-x.v)<1e-9?0:y.v-x.v)
 forecast=options[0].v
}
const games=['Klassiskt','Rekordjakt','Blitz']
const budgets=[[0],[300,320,340],[100,250,500,1000,5000]]
let draft=0,limit=0
function setupGame(i){
 if(loading)return
 pause();render()
 draft=i;limit=budgets[i].includes(race()?.limit)?race().limit:budgets[i][i===2?1:0]
 settings()
 $('setup').showModal()
}
function settings(){
 $('types').innerHTML=games.map((n,i)=>'<button aria-pressed="'+(i===draft)+'" onclick="draft='+i+';limit=budgets[draft][draft===2?1:0];settings()">'+n+'</button>').join('')
 $('explain').textContent=['Spela ett parti på 15 omgångar. Råden maximerar din förväntade slutpoäng.','Nå minst ditt poängmål på så få kast som möjligt. Du kan börja om gratis. Alla kast räknas.','Få högsta möjliga rekord innan kasten tar slut. Bara färdiga protokoll räknas. Omstart är gratis.'][draft]
 $('amount').textContent=['', 'Poängmål','Antal kast'][draft]
 $('amounts').innerHTML=draft?budgets[draft].map(n=>'<button aria-pressed="'+(n===limit)+'" onclick="limit='+n+';settings()">'+count(n)+'</button>').join(''):''
 $('replace').textContent=(g.r||mask!==32767||race()?.used)?'Ett nytt spel ersätter det pågående spelet.':''
 $('launch').textContent=['Starta klassiskt','Jaga '+limit+' poäng','Starta Blitz'][draft]
}
function launch(){
 finishLog(!ended())
 $('setup').close()
 let mode=g.mode
 g={...fresh(),mode}
 if(draft)g.race={kind:draft===1?'target':'blitz',limit,best:0,used:0,attempt:1,complete:0}
 refreshBoard()
}
function save(){
 try{localStorage.setItem(gameKey,JSON.stringify(g))}catch{}
}
async function refreshBoard(){
 const current=++epoch
 turn=null;options=[];held=0;choice=null
 tally();save()
 if(!timer)window.scrollTo(0,0)
 if(race()&&mask&&!finished()){
 loading=true
 $('restart').disabled=true
 $('playArea').inert=true
 $('wait').hidden=false
 $('wait').innerHTML='Hämtar strategi …'
 try{const t=await loadPlan(race(),remaining(mask));if(current!==epoch)return;table=t}
 catch(e){
 pause();console.error(e)
 $('wait').innerHTML='Strategin kunde inte hämtas. <button class="outline" onclick="refreshBoard()">Försök igen</button> <button class="outline" onclick="loading=false;setupGame(0)">Byt spel</button>'
 return
 }
 }
 loading=false;$('restart').disabled=false;$('playArea').inert=false;$('wait').hidden=true
 calc();recommend();render()
}
function nextTry(drop=false){
 pause()
 const s=race()
 if(!s||loading||finished())return
 if(drop&&g.r&&g.mode===1)g.last=options[0].drop?'Omstart var bästa valet.':'Du började om. Rådet var att välja “'+options[0].label+'”.'
 const msg=drop?g.last:'Förra partiet gav '+pointsNow()+' poäng.'
 s.attempt++;s.plan=null
 g={...fresh(),mode:g.mode,race:s,last:msg}
 refreshBoard()
}
function manualDrop(){
 if(blitz()&&left()<15)return
 ask('Avbryt försöket? Redan använda kast räknas fortfarande.',()=>nextTry(true))
}
function planName(){
 const p=race()?.plan||'mean'
 return p==='mean'?'Klassiskt spel':p[0]==='p'?'Snabbspel':p[0]==='t'?'Mål '+p.slice(1):'Sikta över '+p.slice(1)
}
function racePanel(){
 const s=race(),i=s?blitz()?2:1:0
 $('variants').innerHTML=games.map((n,j)=>'<button aria-pressed="'+(i===j)+'" onclick="setupGame('+j+')">'+n+'</button>').join('')
 $('session').hidden=!s
 if(!s)return
 const over=finished()
 const stat=blitz()?count(left())+' kast kvar':'Mål '+s.limit+' p'
 $('session').innerHTML='<div><b>'+stat+'</b><span>Försök '+s.attempt+' · '+(blitz()?count(s.limit)+' kast':count(s.used)+(s.used===1?' kast använt':' kast använda'))+'</span></div><div><span>Rekord</span><strong>'+(s.complete?s.best+' p':'–')+'</strong></div>'
 $('stats').innerHTML=[['Poäng',pointsNow()],['Klara partier',s.complete],['Bonusläge',(b-63+maxima.slice(0,6).reduce((a,v,j)=>a+(mask>>j&1?v*.6:0),0)>0?'+':'')+(b-63+maxima.slice(0,6).reduce((a,v,j)=>a+(mask>>j&1?v*.6:0),0))]].map(([l,x])=>'<div>'+l+'<strong>'+x+'</strong></div>').join('')
 $('simulation').hidden=true
 const top=options[0],coach=g.mode===1,bot=g.mode===2
 let info= g.last?'<h2>Senaste beslutet</h2><p>'+g.last+'</p>':''
 if(!over&&mask){
 info+='<h2>'+(blitz()?'Blitz · '+planName():'Rekordjakt · '+s.limit+' p')+'</h2><p>'+(blitz()?'Strategin väljs vid varje ny start utifrån rekord och kast kvar. Bara färdiga partier räknas.':'Nå minst '+s.limit+' poäng på så få kast som möjligt. Omstart kostar inga extra kast.')+'</p>'
 if(g.r&&!coach&&!options[0].drop){
 info+='<h3>Alternativ</h3>'+options.slice(0,5).map((o,i)=>'<div class="row '+(!i?'best':'')+'">'+o.label+(o.j==null?'':' · '+o.p+' p')+'<b>'+(i?'−'+fmt(forecast-o.v):'Bäst')+'</b></div>').join('')+'<p class="muted">Skillnad i '+(hunt()&&left()>=15?'kastvärde jämfört med bästa beslutet.':'strategins poängvärde.')+'</p>'
 }
 }
 const btn=(label,fn,alt=false)=>'<button class="'+(alt?'alt':'')+'" onclick="'+fn+'">'+label+'</button>'
 if(!mask||over){
 pause()
 $('advice').innerHTML='<h2>'+(over?blitz()?'Blitz klar · '+s.best+' p':'Målet nått · '+pointsNow()+' p':pointsNow()+' poäng')+'</h2><p>'+(over?(blitz()?count(s.used)+' av '+count(s.limit)+' kast använda. '+(left()?'För få kast för ett nytt parti.':'Kasten är slut.'):count(s.used)+' kast på '+s.attempt+' försök.'):'Rekordet är '+s.best+' poäng.')+'</p>'
 $('actions').innerHTML=over?btn('Nytt spel','resetGame()'):btn('Nästa försök','nextTry()')
 info='<h2>'+(over?'Resultat':'Partiet är klart')+'</h2><p>'+s.complete+' avslutade av '+s.attempt+' försök. '+(mask?'Ofullständiga protokoll räknas inte.':'Senaste partiet gav '+pointsNow()+' poäng.')+'</p>'+info
 }else{
 if(!g.r)$('advice').innerHTML='<h2>'+(g.prev?'Nästa omgång':blitz()?'Jaga ditt bästa resultat':'Sikta på '+s.limit+' poäng')+'</h2><p>'+(g.prev?'Slå alla fem tärningarna.':coach?'Gör ditt val och få återkoppling.':blitz()?planName()+' · Ditt rekord följer med vid omstart.':'Du får råd om när det lönar sig att börja om.')+'</p>'
 if(g.r&&top.drop&&!coach){
 $('advice').innerHTML='<h2>Börja om</h2><p>Ett nytt försök ger bättre utsikter per kast.</p>'
 if(!timer)$('actions').innerHTML=btn('Börja om','nextTry(true)')+(bot?'':(canRoll()&&held!==31?btn(held?'Slå om olåsta':'Slå om alla','step()',true):'')+btn('Visa protokoll',"$('protocol').scrollIntoView()",true))
 }
 if(g.r&&!canRoll()&&g.r<3&&!timer&&!top.drop){
 $('advice').innerHTML='<h2>'+(coach?'Välj en rad':top.label)+'</h2><p>Du behöver spara ett kast per återstående rad.</p>'
 $('actions').innerHTML=coach?btn('Visa protokoll',"$('protocol').scrollIntoView()"):btn(top.label+' · '+top.p+' p','record('+top.j+')')
 }
 if(!timer&&!bot&&(g.r||g.prev)&&(!top?.drop||coach)&&left()>=15)$('actions').innerHTML+=btn('Avbryt försök','manualDrop()',true)
 }
 $('analysis').innerHTML=info
}
function canRoll(){return g.r<3&&left()>=remaining(mask)}
