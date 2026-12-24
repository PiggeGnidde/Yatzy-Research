const $=s=>document.getElementById(s),fmt=x=>x.toFixed(2).replace('.',','),count=x=>x.toLocaleString('sv-SE')
const fresh=()=>({scores:Array(15).fill(null),a:[],r:0,loss:0,luck:0,last:'',mode:0})
let g=fresh(),mask,b,total,forecast,options=[],choice=0,held=0,timer,worker
let gameKey="optimal-yatzy1"
function face(v,mini=false){
 return '<span class="face '+(mini?'mini':'')+'">'+[[],[5],[1,9],[1,5,9],[1,3,7,9],[1,3,5,7,9],[1,3,4,6,7,9]][v].map(k=>'<i style="grid-area:'+Math.ceil(k/3)+'/'+((k-1)%3+1)+'"></i>').join('')+'</span>'
}
$('logo').innerHTML=face(5,true)
const modeNames=['Oracle','Coach','Autopilot'],icons=['M2 12Q12 -3 22 12Q12 27 2 12ZM9 12a3 3 0 1 0 6 0a3 3 0 1 0 -6 0','M2 9L12 4L22 9L12 14ZM6 12V17Q12 22 18 17V12M22 9V16','M5 5L14 12L5 19ZM16 5L23 12L16 19Z']
function tally(){
 mask=b=total=0
 g.scores.forEach((s,j)=>{if(s===null)mask|=1<<j;else{total+=s;if(j<6)b+=s}})
}
function calc(){
 tally();options=[]
 forecast=total+val(mask,b)
 if(race()&&(!blitz()||left()>=15||!hunt()))return raceOptions()
 if(!g.r)return
 let i=id(g.a),p=points[i-210]
 for(let j=0;j<15;j++)if(mask>>j&1)options.push({j,p:p[j],v:total+p[j]+val(mask^(1<<j),b+(j<6?p[j]:0)),label:(p[j]?'Skriv ':'Stryk ')+names[j].toLowerCase()})
 if(canRoll()){
 const e=evaluate(mask,b).ev[3-g.r],seen=new Set()
 for(let k=0;k<31;k++){
 let a=g.a.filter((_,t)=>k>>t&1),h=id(a)
 if(seen.has(h))continue
 seen.add(h)
 options.push({k,h,v:total+e[h],label:h?'Behåll '+hands[h].join(', '):'Slå om alla'})
 }
 }
 options.sort((x,y)=>Math.abs(y.v-x.v)<1e-10?0:y.v-x.v)
 forecast=options[0].v
}
function recommend(){
 const manual=canRoll()&&g.mode!==2 && g.r>0 && g.r<3 && g.locks!=null
 held=manual?g.locks:g.mode===1?0:options[0]?.k||0
 choice=manual||g.mode===1?null:options[0]?.j??null
}
function changeMode(i){pause();if(i!==g.mode&&tracker().log&&!ended())tracker().log.mode=3;g.mode=i;recommend();render()}
function pause(){clearTimeout(timer);timer=null}
function choose(k){if(!canRoll())return;g.locks=held=k;choice=null;render()}
function decide(o){
 let cost=Math.max(0,forecast-o.v);g.loss+=cost
 noteDecision(o,cost)
 if(race()){
 g.last='Ditt val var '+o.label+'. '+(cost<1e-8?'Bästa valet.':'Bäst var '+options[0].label+'. Skillnad '+fmt(cost)+(hunt()&&left()>=15?' i kastvärde.':' i poängvärde.'))
 return
 }
 g.last='Ditt val: '+o.label+'. '+(cost<1e-9?'Optimalt val.':'Bäst: '+options[0].label+'. Förlust: '+(cost<.005?'under 0,01':fmt(cost))+' p.')
}
function rollDice(o){
 startLog()
 let prev=forecast,keep=0
 if(o){decide(o);prev=o.v;keep=o.k}
 g.a=Array.from({length:5},(_,i)=>keep>>i&1?g.a[i]:1+Math.floor(Math.random()*6))
 if(race())race().used++
 g.r++;g.locks=g.r===2 && keep?keep:null;calc();g.luck+=forecast-prev;recommend();render(keep)
}
function record(j){
 let o=options.find(x=>x.j===j);if(!o)return
 decide(o);g.scores[j]=o.p;g.prev=g.a;g.locks=null;g.r=0;g.a=[]
 if(race()){
 tally()
 if(!mask){race().complete++;race().best=Math.max(race().best,pointsNow());pause()}
 refreshBoard();return
 }
 calc();recommend();render()
 if(!timer)window.scrollTo(0,0)
}
function ask(q,fn){$('query').textContent=q;$('yes').onclick=()=>{$('confirmBox').close();fn()};$('confirmBox').showModal()}
function selectScoreRow(j){
 if(g.mode!==1&&j===options[0].j)return record(j)
 let o=options.find(x=>x.j===j)
 ask(o.label+' ('+o.p+' p)?',()=>record(j))
}
function resetGame(){setupGame(race()?blitz()?2:1:0)}
function step(){
 if(!mask||loading||finished())return
 if(g.mode===2&&options[0]?.drop)return nextTry(true)
 if(!g.r)return rollDice()
 if(choice!==null)return record(choice)
 if(!canRoll()||held===31)return $('protocol').scrollIntoView({block:'start'})
 // Equivalent hands share a value, but the selected positions must stay fixed.
 const h=id(g.a.filter((_,i)=>held>>i&1))
 rollDice({...options.find(o=>o.h===h),k:held})
}
function auto(){
 if(timer){pause();render();return}
 function tick(){timer=setTimeout(tick,race()?340:820);if(loading)return;step();if(!mask){pause();render()}}
 tick()
}
function render(anim=-1){
 if(ended())finishLog(false)
 try{localStorage.setItem(gameKey,JSON.stringify(g))}catch{}
 const bot=g.mode===2,coach=g.mode===1,done=!mask,top=options[0],round=g.scores.filter(x=>x!==null).length
 $('modes').innerHTML=modeNames.map((x,i)=>'<button aria-pressed="'+(i===g.mode)+'" class="'+(i===g.mode?'active':'')+'" onclick="changeMode('+i+')"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"><path d="'+icons[i]+'"/></svg>'+x+'</button>').join('')
 $('round').textContent='Omgång '+Math.min(round+1,15)+' av 15'
 $('roll').innerHTML=done?'Klart':('Slag '+g.r+' av 3 '+[1,2,3].map(i=>'<i class="'+(g.r>=i?'on':'')+'"></i>').join(''))
 $('dice').innerHTML=(g.r?g.a:g.prev||[3,5,1,6,4]).map((v,i)=>'<button class="die '+(!g.r?'idle':held>>i&1?'held':anim>=0&&!(anim>>i&1)?'rolling':'')+'" aria-label="Tärning '+(i+1)+', '+v+'" aria-pressed="'+!!(held>>i&1)+'" '+(!g.r||bot||!canRoll()?'disabled':'onclick="choose('+(held^(1<<i))+')"')+'>'+face(v)+'</button>').join('')
 let title=done?'Du fick '+forecast+' poäng':!g.r?(round?'Dags för nästa omgång':'Redo för första slaget?'):coach?(g.r===3?'Var vill du skriva?':'Vilka vill du behålla?'):top.label
 let desc=done?'Alla 15 rader är ifyllda. Här är sista slaget.':!g.r?['Oracle visar bästa draget efter varje slag.','Välj själv och få respons efter varje beslut.','Låt datorn spela med optimal strategi.'][g.mode]:bot?'Autopiloten väljer bästa draget.':g.r===3||held===31?'Välj en ledig rad i protokollet.':'Tryck på tärningarna du vill spara eller släppa.'
 const different=g.mode===0 && g.r>0 && g.r<3 && choice===null &&
   top.h!==id(g.a.filter((_,i)=>held>>i&1))
 if(different){title='Råd: '+top.label;desc='Slaget följer dina markeringar. Tryck för att låsa eller släppa.'}
 $('advice').innerHTML='<h2>'+title+'</h2><p>'+desc+'</p>'
 let btn=(label,action,alt=false)=>'<button class="'+(alt?'alt':'')+'" onclick="'+action+'">'+label+'</button>'
 let label=!g.r?'Slå tärningarna':choice!==null?top.label+' · '+top.p+' p':g.r===3||held===31?'Visa protokoll':held?'Slå om '+(5-g.a.filter((_,i)=>held>>i&1).length)+' st':'Slå om alla'
 $('actions').innerHTML=done?btn('Spela igen','resetGame()'):timer?btn('Pausa','auto()'):btn(label,g.r===3&&choice===null?"$('protocol').scrollIntoView()":'step()')+(bot?btn('Spela klart','auto()',true):g.r&&g.r<3&&held!==31?btn('Välj rad',"$('protocol').scrollIntoView()",true):'')
 if(different && top.k!==undefined)$('actions').innerHTML+=btn('Markera enligt råd','choose('+top.k+')',true)
 if(different && top.j!==undefined)$('actions').innerHTML+=btn(top.label+' · '+top.p+' p','selectScoreRow('+top.j+')',true)
 $('stats').innerHTML=[[done?'Slutpoäng':'Prognos',fmt(forecast)],['Tur',(g.luck>0?'+':'')+fmt(g.luck)],['Beslutsförlust',fmt(g.loss)]].map(([l,x])=>'<div>'+l+'<strong>'+x+'</strong></div>').join('')
 $('score').textContent=(total+(b>=63?50:0))+' p'
 let html=''
 names.forEach((n,j)=>{
 let s=g.scores[j],free=s===null,available=free&&g.r,best=available&&!coach&&top.j===j
 const selectable=available&&!bot
 const state=free?(selectable?'possible':available?'preview':'free'):s===0?'crossed':'filled'
 const value=free?(available?points[id(g.a)-210][j]:''):s===0?'–':s
 const status=free?(available?(bot?'Möjlig':'Valbar'):'Ledig'):s===0?'Struken':'Tagen'
 const lock='<svg aria-hidden="true" viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.8"><rect x="4" y="9" width="12" height="9" rx="2"/><path d="M6 9V6a4 4 0 0 1 8 0v3M10 12v3"/></svg>'
 const mark=free?(best?'<span class="tip">Bäst</span>':''):s===0?'<span class="strike">Struken</span>':lock
 const attrs=selectable?'data-score-row="'+j+'"':'disabled'
 const label=[n,status,typeof value==='number'?value+' poäng':'',best?'Rekommenderad':''].filter(Boolean).join(', ')
 html+='<button class="row '+state+(best?' best':'')+'" '+attrs+' aria-label="'+label+'">'+(j<6?face(j+1,true):'')+'<span class="category">'+n+'</span>'+mark+'<b>'+value+'</b></button>'
 if(j===5)html+='<div class="row summary">Delsumma<b>'+b+' / 63</b></div><div class="row summary">Bonus<b>'+(b>=63?'+50':(mask&63)?'–':'0')+'</b></div>'
 })
 $('card').innerHTML=html
 let info=''
 if(coach&&g.last)info='<h2>Senaste beslutet</h2><p>'+g.last+'</p>'
 if(!race()&&!coach&&g.r){
 info='<h2>Alternativ</h2><div class="row muted">Drag<b>Prognos</b><small>Förlust</small></div>'
 let selected=choice!==null?null:options.find(o=>o.h===id(g.a.filter((_,i)=>held>>i&1)))
 let shown=options.slice(0,5)
 if(selected&&!shown.includes(selected))shown.push(selected)
 info+=shown.map(o=>'<button class="row '+(o===top?'best':'')+'" '+(bot?'disabled':o.j!==undefined?'data-score-row="'+o.j+'"':'onclick="choose('+o.k+')"')+'>'+o.label+(o.j!==undefined?' · '+o.p+' p':o===selected?' ✓':'')+'<b>'+fmt(o.v)+'</b><small>'+fmt(Math.max(0,forecast-o.v))+'</small></button>').join('')
 }else if(done)info+='<h2>Partiet i siffror</h2><p>Startvärde 248,44 '+(g.luck<0?'− ':'+ ')+fmt(Math.abs(g.luck))+' i tur − '+fmt(g.loss)+' i beslutsförlust ≈ '+forecast+' poäng.</p>'
 else if(!info)info='<h2>'+(!round?'Så fungerar '+modeNames[g.mode]:'Senaste omgången')+'</h2><p>'+(round?g.last:[ 'Efter slaget markeras de tärningar du bör behålla. Följ rådet eller testa ett eget drag och jämför prognoserna.','Du får se bästa draget först när du har valt. Försök hålla beslutsförlusten på noll.','Tryck på Spela klart för ett helt parti eller simulera många spel nedan.'][g.mode])+'</p>'
 $('analysis').innerHTML=info
 $('simulation').hidden=!bot
 racePanel()
}
function runs(){
 $('runs').innerHTML=worker?'<button onclick="worker.terminate();worker=null;runs()">Stoppa</button>':[100,10000,1000000].map(n=>'<button onclick="simulate('+n+')">'+count(n)+'</button>').join('')
}
function simulate(n){
 worker=new Worker('sim.js');runs();$('results').textContent='Startar …'
 worker.onmessage=({data:d})=>{
 $('results').innerHTML='<progress value="'+d.i+'" max="'+n+'"></progress>'+count(d.i)+' spel · Snitt <b>'+fmt(d.avg)+'</b><br>Lägst '+d.lo+' · Högst '+d.hi+' · Minst 300 p: '+fmt(100*d.k/d.i)+' %'
 if(d.i===n){worker.terminate();worker=null;runs()}
 }
 worker.onerror=()=>{$('results').textContent='Simuleringen avbröts.';worker=null;runs()}
 worker.postMessage({n,V})
}
// Avoid inline write(): browser handlers can resolve it to document.write.
for (const panel of ['card','analysis']) {
  $(panel).addEventListener('click', event => {
    const row = event.target.closest('button[data-score-row]')
    if (row && !row.disabled) selectScoreRow(Number(row.dataset.scoreRow))
  })
}
$('advice').textContent='Hämtar strategitabellen …'
const connected=typeof restoreOffer==='function'?connectScores().then(()=>{if(location.hash)restoreOffer()}):new Promise(()=>{if(location.search!=='?v=9')location.replace('/?v=9'+location.hash);else $('advice').textContent='Resultatdelen kunde inte laddas. Ladda om sidan.'})
fetch('values.bin').then(r=>r.arrayBuffer()).then(buf=>{
 V=new Float64Array(buf)
 if(Math.abs(val(32767,0)-248.43998938)>1e-6||V.length!==2097152)throw Error()
 runs();return connected.then(()=>{if(owner)gameKey+=':'+owner;try{g=JSON.parse(localStorage.getItem(gameKey))||fresh()}catch{};return refreshBoard()})
}).catch(()=>{$('advice').innerHTML='Kunde inte läsa strategin. <button onclick="location.reload()">Försök igen</button>'})
