<!doctype html><html lang="sv"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Yatzy med minne</title>
<style>
*{box-sizing:border-box}body{max-width:860px;margin:auto;background:#f6f5ee;color:#153a30;padding:clamp(12px,4vw,36px);font:16px/1.5 system-ui;font-variant-numeric:tabular-nums}h1,h2{font-family:Georgia;margin:.3em 0;line-height:1.13}h1{font-size:clamp(32px,6vw,52px)}article{background:white;border:1px solid #dcded4;border-radius:20px;padding:clamp(12px,3vw,26px);margin:18px 0}select,button{font:inherit;padding:.45em;color:inherit;background:white;border-radius:9px;border:1px solid #b8c5bb;cursor:pointer}select{max-width:100%}#keys{display:grid;grid-template-columns:1fr 1fr;gap:6px;margin-top:12px}button{font-size:14px;text-align:left}button[aria-pressed=true]{background:#e5f2e8;font-weight:650}i{display:inline-block;width:10px;height:10px;border-radius:50%;margin-right:5px}svg{width:100%;display:block}input{width:100%;accent-color:#176849}table{width:100%;border-collapse:collapse;font-size:clamp(12px,2.4vw,16px)}td,th{padding:.48em .2em;text-align:right;border-bottom:1px solid #e8ebe7}td:first-child,th:first-child{text-align:left}tr.active{background:#e5f2e8}small{color:#48625a}#metric{font-size:1.65rem;font-weight:bold}#metric span{font-size:16px;font-weight:500}summary{cursor:pointer}p{margin:.65em 0}
</style>
<small>WP16 &nbsp; / &nbsp; 24 DECEMBER 2026</small><h1>Yatzy med minne</h1>
<p>Vad är en ärvd tärning värd? Välj ett mått och jämför fyra regler för nästa omgångs första slag. Alla spelare maximerar förväntad slutpoäng.</p>
<article><select id="measure" aria-label="Mätetal"><option value="2">Optimalt snitt</option><option value="12">Minst 300 poäng</option><option value="14">Minst 340 poäng</option><option value="10">Yatzy på protokollet</option><option value="9">Bonus</option><option value="6">Antal ärvda i snitt</option><option value="7">Ärvda sexor i snitt</option></select>
<div id="keys"></div><svg id="chart" viewBox="0 0 380 230" role="img" aria-label="Jämförelse mellan fyra arvsregler"></svg>
<label for="knob" id="caption"></label><input id="knob" type="range" min="0" max="10" value="6" step="2">
<div id="metric" aria-live="polite"></div><p id="desc"></p>
<table id="grid"></table>
</article>
<article><h2>Var hamnar poängen?</h2><p id="focus"></p><table id="card"></table></article>
<details open><summary>Regler och beräkning</summary><p>Första omgången är vanlig svensk Yatzy. Vid varje övergång bevaras några tärningar. Övriga slås på nytt och alla fem bildar slag ett. Du får därefter två fria omslag. Ingen tärning är låst efter övergången.</p>
<p>Vågrät axel visar k för de tre första reglerna. Vid oberoende arv visar den 5p, det förväntade antalet ärvda tärningar. För fritt val är k ett tak. Snittpoängen är beräknad med dynamisk programmering. Övriga mått bygger på en miljon simulerade partier per regel och värde. Linjerna mellan mätpunkterna är en visuell hjälp.</p></details>
<script>
const data=DATA,keys=['K','E','R','P'],names=['Välj högst k','Välj exakt k','Lotten väljer k','Oberoende arv'],clr=['#08644a','#b45215','#3055b0','#923f82'],el=id=>document.getElementById(id),fmt=(x,d=2)=>x.toFixed(d).replace('.',',')
let sel=0
function draw(){
 const m=+el('measure').value,scale=[9,10,12,14].includes(m)?100:1,kn=el('knob')
 kn.step=sel===3?1:2
 if(sel!==3)kn.value=2*Math.round(kn.value/2)
 let k=kn.value/2,arr=keys.map(t=>data.filter(r=>r[0]===t)),all=data.map(r=>r[m]*scale),low=Math.floor(Math.min(...all)),hi=Math.ceil(Math.max(...all)),x=u=>44+64*u,y=v=>195-168*(v-low)/(hi-low),value=v=>fmt(v*scale,m===14?3:2)+(scale===100?' %':'')
 el('keys').innerHTML=names.map((n,i)=>'<button aria-pressed="'+(i===sel)+'" onclick="sel='+i+';draw()"><i style="background:'+clr[i]+'"></i>'+n+'</button>').join('')
 let s=''
 for(let i=0;i<=4;i++){let t=low+i*(hi-low)/4;s+='<path d="M44 '+y(t)+'h320" stroke="#e0e6df"/><text x="38" y="'+(y(t)+4)+'" text-anchor="end">'+fmt(t,hi-low>15?0:1)+'</text>'}
 for(let i=0;i<=5;i++)s+='<text x="'+x(i)+'" y="215" text-anchor="middle">'+i+'</text>'
 s+='<path d="M'+x(k)+' 18V195" stroke="#444" stroke-dasharray="3 4"/>'
 for(let i of [...keys.map((_,j)=>j).filter(j=>j!==sel),sel]){
 let p=arr[i].map(r=>[x(r[1]),y(r[m]*scale)])
 s+='<polyline stroke="'+clr[i]+'" stroke-width="'+(i===sel?3:1.6)+'" fill="none" points="'+p.map(v=>v.join(',')).join(' ')+'"/>'+p.map(([a,b])=>'<circle cx="'+a+'" cy="'+b+'" r="'+(i===sel&&a===x(k)?5:2.6)+'" fill="'+clr[i]+'"/>').join('')
 }
 el('chart').innerHTML='<g font-size="12" fill="#26483e">'+s+'</g>'
 const r=arr[sel].find(v=>v[1]===k)
 el('caption').textContent=names[sel]+(sel===3?' · p = '+fmt(k/5,1):' · k = '+k)
 el('metric').innerHTML=value(r[m])+' <span> · '+fmt(r[2]-data[0][2])+' p mot klassiskt</span>'
 el('desc').textContent=['Du bestämmer både antalet och vilka tärningar som följer med.','Du bestämmer vilka som följer med, men antalet är givet.','Exakt k slumpmässigt valda tärningar följer med.','Varje tärning överlever oberoende med sannolikhet p.'][sel]
 el('grid').innerHTML='<tr><th>'+(sel===3?'p':'k')+'</th><th>Snitt</th><th>Bonus</th><th>Yatzy</th><th>340+</th></tr>'+arr[sel].map(a=>'<tr class="'+(a===r?'active':'')+'"><td>'+(sel===3?fmt(a[1]/5,1):a[1])+'</td><td>'+fmt(a[2])+'</td>'+[9,10,14].map(j=>'<td>'+fmt(100*a[j],j===14?3:1)+' %</td>').join('')+'</tr>').join('')
 el('focus').textContent=el('caption').textContent+' jämfört med klassiskt spel.'
 el('card').innerHTML='<tr><th>Rad</th><th>Klassiskt</th><th>Arv</th><th>Skillnad</th></tr>'+['Ettor','Tvåor','Treor','Fyror','Femmor','Sexor','Par','Två par','Tretal','Fyrtal','Liten stege','Stor stege','Kåk','Chans','Yatzy','Bonus'].map((l,i)=>{let f=a=>i===15?50*a[9]:a[18+i],v=f(r),b=f(data[0]);return '<tr><td>'+l+'</td><td>'+fmt(b)+'</td><td>'+fmt(v)+'</td><td>'+(v>b?'+':'')+fmt(v-b)+'</td></tr>'}).join('')
}
el('knob').oninput=el('measure').onchange=draw;draw()
</script></html>
