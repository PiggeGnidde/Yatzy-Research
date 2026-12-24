const reply=(body,status=200)=>Response.json(body,{status,headers:{'Cache-Control':'private, no-store',Vary:'Cookie'}})
const int=(x,max)=>Number.isSafeInteger(x)&&x>=0&&x<=max
function valid(r){
 if(!r||typeof r.id!=='string'||!/^[-a-zA-Z0-9.]{1,90}$/.test(r.id)||!int(r.date,Date.now()+86400000)||!int(r.mode,3)||![0,100,250,500,1000,5000,300,320,340].includes(r.kind)||!int(r.score,374)||typeof r.aborted!=='boolean'||!Number.isFinite(r.loss)||!Number.isFinite(r.luck))return false
 if(![r.n,r.parts,r.best].every(a=>Array.isArray(a)&&a.length===3&&a.every(Number.isFinite)))return false
 if(r.kind&&![r.tries,r.used,r.complete].every(x=>int(x,1e9)))return false
 const w=r.worst
 return (!w||(typeof w.opt==='string'&&typeof w.own==='string'&&typeof w.dice==='string'&&Number.isFinite(w.cost)))&&JSON.stringify(r).length<=1500
}
export default {async fetch(req,env){
 const url=new URL(req.url)
 if(url.pathname!='/api/results')return env.ASSETS.fetch(req)
 const user=req.headers.get('oai-authenticated-user-id')
 if(!user)return reply({guest:true},401)
 const key=Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256',new TextEncoder().encode(user))),x=>x.toString(16).padStart(2,'0')).join('')
 try{
 if(req.method==='GET'){
 const {results}=await env.DB.prepare('SELECT payload FROM results WHERE owner=? ORDER BY played DESC,game DESC LIMIT 2000').bind(user).all()
 return reply({key,rows:results.map(r=>JSON.parse(r.payload))})
 }
 if(req.method!=='POST')return reply({},405)
 if(req.headers.get('X-Score-Key')!==key||!req.headers.get('Content-Type')?.startsWith('application/json')||req.headers.get('Sec-Fetch-Site')==='cross-site')return reply({},403)
 if(+req.headers.get('content-length')>64000)return reply({},413)
 const rows=await req.json().catch(()=>null)
 if(!Array.isArray(rows)||!rows.length||rows.length>30||!rows.every(valid))return reply({},400)
 const add=env.DB.prepare('INSERT OR IGNORE INTO results(owner,game,played,payload) VALUES(?,?,?,?)')
 const trim=env.DB.prepare('DELETE FROM results WHERE owner=? AND game IN (SELECT game FROM results WHERE owner=? ORDER BY played DESC,game DESC LIMIT -1 OFFSET 2000)')
 await env.DB.batch([...rows.map(r=>add.bind(user,r.id,r.date,JSON.stringify(r))),trim.bind(user,user)])
 return reply({ok:true})
 }catch(e){console.error('score-storage',req.method,e.name);return reply({unavailable:true},503)}
}}
