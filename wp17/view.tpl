<!doctype html><html lang="sv"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><title>Hur många val behöver Bellman?</title>
<style>
*{box-sizing:border-box}body{max-width:820px;margin:auto;padding:clamp(12px,4vw,36px);background:#f6f5ee;color:#153a30;font:16px/1.5 system-ui;font-variant-numeric:tabular-nums}h1,h2{font-family:Georgia,serif;line-height:1.15;margin:8px 0}article{background:#fff;border:1px solid #dcded4;border-radius:20px;padding:clamp(12px,3vw,26px);margin:18px 0}select{font:inherit;padding:8px;border:1px solid #b8c5bb;background:white;border-radius:9px;color:inherit;max-width:100%}input,svg{width:100%;accent-color:#176849}#metrics{display:grid;grid-template-columns:repeat(3,1fr);margin:10px 0;text-align:center;font-size:14px;background:#edf4ed;padding:12px 0;border-radius:12px}strong{display:block;font-size:clamp(18px,4vw,24px)}table{width:100%;border-collapse:collapse;font-size:clamp(13px,3vw,16px)}td,th{text-align:right;border-bottom:1px solid #edf0ea;padding:5px 2px}td:first-child,th:first-child{text-align:left}.on{background:#ffedbb}small{color:#48625a}p{margin:.65em 0}summary{cursor:pointer}svg{display:block}
</style>
<small>WP17 · OPTIMAL YATZY</small><h1>Hur många val behöver Bellman?</h1>
<p>Du får skriva på någon av de N första lediga raderna. När en rad fylls tar nästa lediga rad plats. Varje omgång börjar med fem nya tärningar.</p>
<article>
<select id="order" aria-label="Ordning"><option>Vanlig ordning</option><option>Yatzy först, sedan ettor osv.</option><option>Omvänd ordning</option><option>Vanlig ordning utan bonus</option></select>
<div id="metrics"></div>
<select id="measure" aria-label="Mätetal"><option>Förväntad poäng</option><option>Vinst av nästa val</option><option>Bonus (%)</option><option>Yatzy (%)</option><option>Standardavvikelse</option></select>
<svg id="plot" viewBox="0 0 360 175"></svg>
<label for="n" id="label"></label><input id="n" type="range" min="1" max="15" value="8">
<p id="hand"></p>
<details><summary>Alla 15 fönsterstorlekar</summary><table id="all"></table></details></article>
<article><h2>Var kommer poängen ifrån?</h2><p id="note"></p><table id="breakdown"></table></article>
<article><h2>När bara en rad är spärrad</h2><p>Vid N = 14 är bara sista raden spärrad och bara under första omgången. Välj vilken rad du lägger sist.</p><select id="last" aria-label="Sista rad"></select><p id="cost"></p></article>
<small>Beräknat med dynamisk programmering och sannolikhetsvikter. Strategin maximerar slutpoäng i snitt. Bonus- och Yatzyandelar gäller den valda strategin vid likvärdiga beslut. Diagrammets staplar börjar vid noll.</small>
<script>
const data=DATA,prices=PRICES,labels=LABELS,$=s=>document.getElementById(s),f=(v,n=2)=>v.toFixed(n).replace('.',',')
$('last').innerHTML=labels.slice(0,15).map(l=>'<option>'+l+'</option>').join('')
$('last').selectedIndex=9
function draw(){
 const t=$('order').selectedIndex,i=$('n').value-1,k=$('measure').selectedIndex,a=data[t],r=a[i],diff=j=>a[j][2]-(j?a[j-1][2]:0)
 $('label').textContent='Antal val, N = '+(i+1)
 $('metrics').innerHTML=[['Snitt',f(r[2])],['Bonus',f(2*r[19],1)+' %'],['Yatzy',f(2*r[18],1)+' %']].map(([l,v])=>'<div>'+l+'<strong>'+v+'</strong></div>').join('')
 const vals=a.map((b,j)=>[b[2],j<14?diff(j+1):0,2*b[19],2*b[18],b[3]][k])
 const max=Math.max(1,...vals),x=j=>14+23.6*j,y=v=>144-112*v/max
 $('plot').innerHTML=vals.map((v,j)=>'<rect x="'+(x(j)-8)+'" y="'+y(v)+'" width="16" height="'+(144-y(v))+'" rx="3" fill="'+(j===i?'#dd9221':'#176849')+'"/><text x="'+x(j)+'" y="163" text-anchor="middle" font-size="11">'+(j+1)+'</text>').join('')+'<text x="'+Math.max(28,Math.min(x(i),331))+'" y="'+(y(vals[i])-7)+'" text-anchor="middle" font-size="13" fill="#153a30">'+(i===14&&k===1?'–':f(vals[i]))+'</text>'
 $('hand').textContent=i===14?'Alla rader är tillgängliga från start.':'Ett val till ger '+f(diff(i+1),3)+' poäng. Till fritt spel återstår '+f(a[14][2]-r[2],3)+' poäng.'
 $('all').innerHTML='<tr><th>N</th><th>Snitt</th><th>Ökning</th><th>Bonus %</th><th>Yatzy %</th></tr>'+a.map((b,j)=>'<tr class="'+(j===i?'on':'')+'"><td>'+(j+1)+'</td><td>'+f(b[2])+'</td><td>'+(j?f(diff(j)):'–')+'</td><td>'+f(b[19]*2,1)+'</td><td>'+f(b[18]*2,1)+'</td></tr>').join('')
 $('note').textContent='Medelpoäng per rad med vald ordning. Skillnaden jämför valt N med fritt spel.'
 $('breakdown').innerHTML='<tr><th>Rad</th><th>N = '+(i+1)+'</th><th>Fritt</th><th>Skillnad</th></tr>'+labels.map((l,j)=>{let v=r[j+4],w=a[14][j+4];return '<tr><td>'+l+'</td><td>'+f(v)+'</td><td>'+f(w)+'</td><td>'+f(v-w)+'</td></tr>'}).join('')
 let c=prices[$('last').selectedIndex]
 $('cost').textContent='Med bonus blir snittet '+f(data[0][14][2]-c,4)+' poäng. Du tappar '+f(c,4)+' poäng mot fritt spel.'
}
for(let id of ['order','measure','n','last'])$(id).oninput=draw
draw()
</script></html>
