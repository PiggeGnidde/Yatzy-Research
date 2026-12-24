<!doctype html><html lang="sv"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Avkoda Bellman</title>
<style>
*{box-sizing:border-box}body{max-width:680px;margin:auto;background:#f6f5ee;color:#153b32;padding:16px;font:16px/1.45 system-ui;font-variant-numeric:tabular-nums}h1,h2{font-family:Georgia,serif;line-height:1.13;margin:10px 0}article{background:white;border:1px solid #d5dad3;border-radius:20px;padding:16px;margin:12px 0}button,select,textarea{border:1px solid #b5c6bf;border-radius:10px;padding:10px;color:inherit;font:inherit;background:white;max-width:100%}textarea,input{width:100%;accent-color:#15654c}textarea{margin:10px 0 2px}button{cursor:pointer}#run{background:#14583f;color:white}small{color:#506859}#err{color:#982d24}table{width:100%;border-collapse:collapse;font-size:clamp(13px,3vw,16px)}td,th{text-align:right;padding:6px 1px;border-bottom:1px solid #ddd}td:first-child,th:first-child{text-align:left}strong{color:#995022}section{display:flex;justify-content:space-between;text-align:center;gap:6px;font-size:14px;background:#edf3ea;padding:12px 6px;border-radius:12px}b{display:block;font-size:clamp(17px,4vw,25px)}summary{cursor:pointer}p{margin:10px 0}
</style>
<small>YATZYKATEKESEN　 /　 WP20</small><h1>Avkoda Bellman</h1>
<p>Vilka rader har din motståndare kvar? Ange en siffra per avslutad omgång. Räkna med 50 bonus direkt när överdelen når 63.</p>
<article><select id="type" aria-label="Typ av serie"><option>Löpande totalsumma</option><option>Ökning per omgång</option></select>
<textarea id="seq" rows="3" aria-label="Poängserie"></textarea><button id="run" disabled>Förbereder…</button> <button id="demo">Exempel</button> <button id="clear">Rensa</button><div id="err" role="alert"></div></article>
<article id="results" hidden><h2 id="heading"></h2><input id="step" type="range" min="1" aria-label="Visa historik fram till omgång">
<section id="metrics"></section><p id="last"></p><p id="mask"></p>
<h2>Gissade protokoll</h2><small>Varje kolumn är en möjlig poängfördelning. Streck betyder struken rad och punkt betyder ledig. Sannolikheterna gäller hela kolumnen.</small>
<table id="rows"></table><p id="count"></p>
<small>Reglaget använder endast information till och med den valda omgången. Senare observationer kan ändra tidigare gissningar.</small></article>
<article><details><summary>Hur räknar den?</summary><p>Modellen antar klassisk svensk Yatzy och en spelare som maximerar sin förväntade poäng. Vid lika bra alternativ används en fast ordning. Avkodaren summerar sannolikheterna för alla möjliga spelvägar som stämmer med serien. Den körs lokalt.</p><p>Rätt rader anger sannolikheten för den mest sannolika uppsättningen lediga rader. Prognos är beräknad slutpoäng. En människa, ett annat sätt att avgöra likvärdiga val eller en spelare som jagar seger kan ge andra sannolikheter.</p></details></article>
<script>
APPJS
const $=id=>document.getElementById(id),pct=w=>(100*w).toFixed(1).replace('.',',')+' %'
let V,R,T
function show(){
 let k=+$('step').value,{a,left,last,best,ev}=R[k-1],top=a.slice(0,3)
 $('heading').textContent='Omgång '+k+' av '+T.length
 $('metrics').innerHTML=['Poäng','Rätt rader','Prognos'].map((x,i)=>'<div>'+x+'<b>'+[T[k-1],pct(best[1]),(T[k-1]+ev).toFixed(1).replace('.',',')][i]+'</b></div>').join('')
 $('last').textContent='Senaste rad · '+names.map((s,i)=>[s,last[i]]).filter(x=>x[1]>.0001).sort((a,b)=>b[1]-a[1]).map(([s,p])=>s+' '+pct(p)).join(' · ')
 $('mask').textContent='Troligast kvar · '+(names.filter((s,j)=>best[0]>>j&1).join(', ')||'inga')
 $('rows').innerHTML='<tr><th>Rad</th><th>Ledig</th>'+top.map(x=>'<th>'+pct(x.w)+'</th>').join('')+'</tr>'+names.map((s,i)=>'<tr><td>'+s+'</td><td style="background:linear-gradient(90deg,#d9eee2 '+left[i]*100+'%,transparent 0)">'+pct(left[i])+'</td>'+top.map(x=>'<td>'+(x.board[i]=='.'?'·':(x.board.charCodeAt(i)-65||'–'))+'</td>').join('')+'</tr>').join('')
 $('count').textContent=a.length+' möjliga protokoll. Visade förslag täcker '+pct(top.reduce((s,x)=>s+x.w,0))+'.'
}
function run(){
 $('err').textContent='';$('results').hidden=true
 try{
 let s=$('seq').value.trim().split(/[\s,;]+/)
 if(s.length>15||s.some(x=>!/^\d{1,3}$/.test(x)))throw Error('Ange 1–15 heltal, separerade med mellanslag.')
 let num=s.map(Number),inc=$('type').selectedIndex?num:num.map((v,i)=>v-(num[i-1]||0)),tot=0
 T=inc.map(x=>tot+=x);R=decode(inc)
 $('step').max=T.length;$('step').value=T.length;$('results').hidden=false;show()
 }catch(e){$('err').textContent=e.message}
}
$('step').oninput=show;$('run').onclick=run
$('demo').onclick=()=>{$('type').selectedIndex=0;$('seq').value='18 36 46 64 76 99 120 124 124 124 140 140 142 142 207';if(V)run()}
$('clear').onclick=()=>{$('seq').value='';$('results').hidden=true;$('err').textContent='';$('seq').focus()}
$('seq').oninput=$('type').onchange=()=>{$('results').hidden=true;$('err').textContent=''}
async function init(){
 try{
 let bytes=Uint8Array.from(atob('BINARY'),c=>c.charCodeAt(0))
 V=new Float64Array(await new Response(new Blob([bytes]).stream().pipeThrough(new DecompressionStream('gzip'))).arrayBuffer())
 $('run').disabled=false;$('run').textContent='Avkoda';$('demo').click();if(R){$('step').value=4;show()}
 }catch(e){$('err').textContent='Öppna filen i en modern webbläsare med stöd för gzip.'}
}
init()
</script></html>
