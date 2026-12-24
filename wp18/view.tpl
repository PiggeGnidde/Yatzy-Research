<!doctype html><html lang="sv"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>WP18 · Det elaka protokollet</title>
<style>
*{box-sizing:border-box}body{margin:auto;max-width:780px;padding:18px;background:#f7f5ef;color:#143e34;font:16px/1.5 system-ui;font-variant-numeric:tabular-nums}h1,h2{font-family:Georgia,serif;line-height:1.13;margin:10px 0}h1{font-size:clamp(29px,5vw,43px)}article{background:white;border:1px solid #dfded4;border-radius:20px;padding:clamp(12px,3vw,24px);margin:16px 0}button,select{background:#fff;border:1px solid #bbb;border-radius:10px;color:inherit;padding:9px;font:inherit;max-width:100%}button{width:44px}button:active{background:#eee}input{width:100%;accent-color:#126546}svg{width:100%;touch-action:pan-y}small{color:#48635e}label{display:flex;align-items:center;gap:12px}table{width:100%;border-collapse:collapse;font-size:clamp(13px,3.8vw,16px)}td,th{padding:5px 1px;text-align:right;border-bottom:1px solid #eee}td:first-child,th:first-child{text-align:left}b{color:#a03e25}#order{display:flex;flex-wrap:wrap;gap:5px;margin:12px 0}span{background:#f0f0eb;border-radius:7px;padding:4px 8px;font-size:14px}.on{background:#155340;color:white}summary{cursor:pointer}p{margin:9px 0}
</style>
<small>APPLIED ABSURD MATHEMATICS　 /　 WP18</small>
<h1>Det elaka protokollet</h1>
<p>Hur mycket kan du sabotera för en perfekt Yatzyspelare genom att bara flytta raderna?</p>
<article><select id="mode" aria-label="Diagram"><option>Poängspann</option><option>Poäng jämfört med medel</option><option>Förväntad slutpoäng</option></select>
<svg viewBox="0 0 540 252" id="chart"></svg>
<small id="legend"></small>
<label><button id="minus">−</button><input id="slider" aria-label="Fönsterbredd" type="range" min="1" max="15" value="3"><button id="plus">+</button></label>
<h2 id="heading"></h2>
<table id="points"></table><p id="stat"></p><small id="note"></small></article>
<article><h2>Prova en ordning</h2><select id="pick" aria-label="Protokoll"><option>Universellt elak</option><option>Elakast hittad för valt N</option><option>Snällast hittad för valt N</option><option>Standard</option></select>
<div id="order"></div><small>Grönt visar raderna du får välja mellan i första omgången. När en fylls öppnas nästa. Du får alltid tre nya slag. Ordningen inom de första N raderna spelar ingen roll.</small></article>
<article><details open><summary>Hur säkra är siffrorna?</summary>
<p>Bellmans rekursion ger förväntad slutpoäng för varje prövad ordning. Bonusen ger 50 poäng vid minst 63 i överdelen.</p>
<p>Vid N från 2 till 8 kommer medel och percentiler från samma 512 slumpade protokoll. Ytterligheterna kommer från en utökad sökning. Spannen är därmed undre gränser. Vid N från 9 till 15 täcks alla olika alternativ. Vid N = 1 är ordningen betydelselös.</p>
<p>Universell elakhet mäts från 0 % vid högsta funna snitt till 100 % vid lägsta. Vi väljer det protokoll vars lägsta elakhet över N = 2–14 är högst bland kandidaterna som testats för alla N.</p></details></article>
<script>
const [R,names,U]=DATA;
const el=id=>document.getElementById(id),fmt=x=>x.toFixed(2).replace('.',','),X=i=>52+i*33.5;
let n=3;
function draw(k){
n=Math.min(15,Math.max(1,k));el('slider').value=n;
const m=el('mode').selectedIndex,r=R[n-1],y=(t,j)=>m===0?t[8]:t[j]-(m===1?t[3]:0),Y=v=>216-(v-[0,-20,100][m])*192/[30,40,150][m];
let s='<rect x="'+(X(n-1)-14)+'" y="12" width="28" height="210" rx="5" fill="#ffefc3"/>';
for(let v of [[0,5,10,15,20,25,30],[-20,-10,0,10,20],[100,130,160,190,220,250]][m])s+='<path stroke="#dbdfd9" d="M43 '+Y(v)+'H535"/><text x="36" text-anchor="end" y="'+(Y(v)+6)+'">'+v+'</text>';
R.forEach((t,i)=>{s+='<text x="'+X(i)+'" y="244" text-anchor="middle">'+(i+1)+'</text>';if(!m)s+='<rect x="'+(X(i)-10)+'" width="20" y="'+Y(t[8])+'" height="'+(216-Y(t[8]))+'" fill="'+(i===n-1?'#bd4a25':'#17664e')+'" rx="3"/>'});
if(m)for(const [j,color] of [[5,'#19664b'],[6,'#2455b7'],[7,'#c0441c'],[1,'#53294c']])s+='<polyline fill="none" stroke="'+color+'" stroke-width="3.5" points="'+R.map((t,i)=>X(i)+','+Y(y(t,j))).join(' ')+'"/><circle cx="'+X(n-1)+'" cy="'+Y(y(r,j))+'" r="5" fill="'+color+'"/>';
el('chart').innerHTML='<g font-size="17" fill="#234439">'+s+'</g>';
el('legend').innerHTML=m?'<strong style="color:#19664b">Snällast</strong> · <strong style="color:#2455b7">Standard</strong> · <b>Universell</b> · <strong style="color:#53294c">Elakast</strong>':'Skillnad mellan högsta och lägsta funna snitt för varje N.';
el('heading').textContent='N = '+n+'  ·  Spann '+fmt(r[8])+' p';
el('points').innerHTML='<tr><th>Protokoll</th><th>Poäng</th><th>Elakhet</th></tr>'+[5,6,3,7,1].map((j,i)=>'<tr><td>'+['Snällast','Standard','Slumpmedel','Universellt','Elakast'][i]+'</td><td>'+fmt(r[j])+'</td><td>'+(r[8]?fmt((r[5]-r[j])*100/r[8])+' %':'–')+'</td></tr>').join('');
el('stat').textContent=r[8]?'Mitten 90 % ligger mellan '+fmt(r[2])+' och '+fmt(r[4])+' p. '+fmt(r[12])+' % ligger under standard.':'Alla ordningar ger samma snitt.';
el('note').textContent=(n>=2&&n<=8?'Sökning bland ':'Fullständig beräkning · ')+r[11].toLocaleString('sv-SE')+' alternativ.';
el('order').innerHTML=Array.from([U,r[9],r[10],'abcdefghijklmno'][el('pick').selectedIndex],(c,i)=>'<span class="'+(i<n?'on':'')+'">'+names[c.charCodeAt(0)-97]+'</span>').join('');
}
el('slider').oninput=e=>draw(+e.target.value);el('plus').onclick=()=>draw(n+1);el('minus').onclick=()=>draw(n-1);el('pick').onchange=el('mode').onchange=()=>draw(n);
el('chart').onclick=e=>{let b=el('chart').getBoundingClientRect();draw(1+Math.round(((e.clientX-b.left)*540/b.width-52)/33.5))};draw(n)
</script></html>
