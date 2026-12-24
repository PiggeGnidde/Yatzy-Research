const guestKey='optimal-yatzy-results-v1'
let owner='',busy=false,remote=new Set(),guestRows=[]
function statusLine(text){
 for(const el of [$('saveStatus'),$('lbStatus')])el.innerHTML=text
}
function mergeLogs(...sets){
 return [...new Map(sets.flat().map(r=>[r.id,r])).values()].sort((a,b)=>b.date-a.date||b.id.localeCompare(a.id)).slice(0,2000)
}
function readLocal(k){
 try{let a=JSON.parse(localStorage.getItem(k)||'[]');if(Array.isArray(a))return a}catch{}
 storageIssue=true;return []
}
function remember(){
 try{localStorage.setItem(logKey,JSON.stringify(logs))}catch{storageIssue=true}
}
function importButton(){
 const local=guestRows.filter(r=>!logs.some(l=>l.id===r.id))
 $('importScores').hidden=!owner||!local.length
 $('importScores').textContent='Kopiera lokala spel till kontot ('+local.length+')'
 return local
}
function importScores(){
 if(!owner)return
 logs=mergeLogs(logs,importButton())
 remember();importButton();showFilters();upload()
}
function signIn(){
 const frag=location.hash.startsWith('#coach=')?location.hash:''
 return '<a target="_top" href="/signin-with-chatgpt?return_to='+encodeURIComponent('/?v=9'+frag)+'">Logga in med ChatGPT</a>'
}
function guestStatus(){
 const msg=storageIssue?'Inget lokalt sparande.':'Gäst · sparas bara här.'
 statusLine(msg+' '+signIn()+' för att spara.')
}
let retryTimer,attempts=0,refreshNeeded=false
const waiting=()=>logs.filter(r=>!remote.has(r.id))
function failure(code){
 const n=owner?waiting().length:0
 const auth=code===401||code===403
 const message=auth?'Kontrollera inloggningen. '+signIn():code===400?'Ett resultat kunde inte läsas.':code===409?'Kontot har ändrats. Öppna spelet med samma konto igen.':code==='verify'?'Servern har inte bekräftat resultatet.':code==='timeout'?'Servern svarade inte i tid.':code==='network'?'Kontrollera anslutningen.':'Serverfel ('+Number(code)+').'
 statusLine((n?n+' spel väntar på att sparas. Stäng inte än. ':'Kunde inte hämta historiken. ')+message+' <button onclick="retryScores()">Försök synka igen</button>'+(n?' <button onclick="backupScores()">Säkerhetskopia</button>':''))
 if(code!==400&&code!==409&&attempts<4)retryTimer=setTimeout(()=>upload(true),[2000,5000,12000,30000][attempts++])
}
function retryScores(){
 attempts=0
 if(!busy)upload(true)
}
async function api(rows){
 const write=!!rows
 const response=await fetch('/api/results?ts='+Date.now(),{
 cache:'no-store',signal:AbortSignal.timeout(12000),
 ...(write?{method:'POST',headers:{'Content-Type':'application/json','X-Score-Key':owner},body:JSON.stringify(rows),keepalive:attempts===0}:{} )
 })
 if(!response.ok)throw response.status
 if(response.redirected)throw 401
 const data=await response.json()
 if(write&&!data.ok)throw 'verify'
 return data
}
async function readAccount(){
 const data=await api()
 if(!data.key||!Array.isArray(data.rows))throw 'verify'
 if(owner&&data.key!==owner)throw 409
 if(!owner){
 guestRows=logs
 owner=data.key;logKey=guestKey+':'+owner
 logs=readLocal(logKey)
 }
 remote=new Set(data.rows.map(r=>r.id))
 logs=mergeLogs(readLocal(logKey),logs,data.rows)
 remember();importButton()
 if($('leader').open)drawScores()
}
async function upload(refresh=false){
 if(busy||(!owner&&!refresh))return
 busy=true
 clearTimeout(retryTimer)
 let error
 try{
 if(refresh||refreshNeeded){
 statusLine('Kontrollerar sparade spel …')
 await readAccount()
 refreshNeeded=false
 }
 const bad=new Set()
 while(true){
 const batch=waiting().filter(r=>!bad.has(r.id)).slice(0,20)
 if(!batch.length)break
 statusLine('Sparar på ditt konto …')
 try{await api(batch)}catch(e){
 if(e!==400)throw e
 for(const row of batch){
 try{await api([row])}catch(single){if(single!==400)throw single;bad.add(row.id)}
 }
 }
 await readAccount()
 if(batch.some(r=>!bad.has(r.id)&&!remote.has(r.id)))throw 'verify'
 }
 if(bad.size)throw 400
 attempts=0
 statusLine('✓ Sparat på ditt ChatGPT-konto · '+logs.length+' spel')
 }catch(e){
 refreshNeeded=true
 error=typeof e==='number'||e==='verify'?e:e?.name==='TimeoutError'?'timeout':'network'
 if(error===401&&!owner)guestStatus()
 else failure(error)
 }finally{busy=false}
}
async function connectScores(){
 guestRows=logs
 await upload(true)
}
function backupScores(){
 const url=new URL(location.href)
 url.hash='backup='+encodeURIComponent(JSON.stringify(waiting().slice(0,10)))
 $('backupText').value=url.href
 $('backupBox').showModal()
 $('backupText').select()
}
function restoreOffer(){
 const hash=location.hash
 let rows=[]
 const m=hash.match(/^#coach=(\d{4}-\d\d-\d\d),(\d{1,3}),(\d{1,5})$/)
 if(m){
 const date=Date.parse(m[1]+'T12:00:00Z'),score=+m[2],loss=+m[3]/100
 if(!Number.isFinite(date)||score>374||date>Date.now()+86400000)return
 rows=[{id:'restore-'+m.slice(1).join('-'),kind:0,mode:1,score,loss,luck:Math.round((score+loss-248.43998938)*100)/100,date,summary:true,aborted:false,n:[0,0,0],parts:[0,0,0],best:[0,0,0]}]
 }else if(hash.startsWith('#backup=')){
 try{rows=JSON.parse(decodeURIComponent(hash.slice(8)))}catch{return}
 if(!Array.isArray(rows)||!rows.length||rows.length>10||!rows.every(r=>r&&typeof r.id==='string'&&Number.isFinite(r.score)&&Number.isFinite(r.loss)&&Number.isFinite(r.date)))return
 }else return
 const duplicate=r=>logs.some(l=>l.id===r.id||(r.summary&&l.mode===1&&!l.kind&&!l.aborted&&l.score===r.score&&fmt(l.loss)===fmt(r.loss)&&Math.abs(l.date-r.date)<=50400000))
 const remaining=rows.filter(r=>!duplicate(r))
 const box=$('restoreBox')
 $('restoreText').textContent=!remaining.length?'Resultatet finns redan i listan.':(m?'Klassiskt · Coach · '+m[1]+' · '+rows[0].score+' p · förlust '+fmt(rows[0].loss)+' p. Beslut per slag saknas och ingår inte i beslutsstatistiken.':remaining.length+' spel från säkerhetskopian.')+(owner?' Lägg till på ditt konto?':' Logga in först för att spara på kontot.')
 $('restoreLogin').innerHTML=owner?'':signIn()
 $('restoreYes').hidden=!owner||!remaining.length
 $('restoreYes').onclick=async()=>{
 if(!owner)return
 if(busy){$('restoreText').textContent='Synkar. Försök igen om några sekunder.';return}
 $('restoreYes').disabled=true
 try{
 await api(remaining)
 await readAccount()
 if(!remaining.every(r=>remote.has(r.id)))throw 'verify'
 history.replaceState(null,'',location.pathname+location.search)
 box.close();showScores();$('lbGame').value=remaining[0].kind;chooseGroup();$('lbMode').value=remaining[0].mode;drawScores();upload()
 }catch{$('restoreText').textContent='Ingen bekräftelse. Behåll länken och försök igen.'}
 finally{$('restoreYes').disabled=false}
 }
 box.showModal()
}
window.addEventListener('online',retryScores)
window.addEventListener('pageshow',e=>{if(e.persisted)retryScores()})
window.addEventListener('hashchange',restoreOffer)
window.addEventListener('beforeunload',e=>{if(owner&&waiting().length){e.preventDefault();e.returnValue=true}})
