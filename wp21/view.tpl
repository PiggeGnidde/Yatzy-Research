<!doctype html><html lang="sv"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Bluff-Yatzy · WP21</title>
<style>
*{box-sizing:border-box}body{max-width:680px;margin:auto;background:#f7f5ed;color:#153f34;padding:18px;font:16px/1.48 system-ui;font-variant-numeric:tabular-nums}article{padding:clamp(12px,3vw,23px);background:#fff;border-radius:20px;margin:17px 0;border:1px solid #d6dfd8}h1,h2{font:700 33px/1.12 Georgia,serif;margin:10px 0}h2{font-size:23px}small{color:#53695f}p{margin:8px 0}svg,input{width:100%;accent-color:#166849}button{background:#115443;color:white;border:0;border-radius:10px;padding:12px;cursor:pointer;font:inherit}button+button{background:#fce7ac;color:#123e31}section{display:flex;align-items:center;justify-content:space-between;margin:9px 0}b{color:#9e3b1b}#v{font-size:25px}#dice{display:flex;gap:8px;margin:12px 0}i{display:grid;grid-template-columns:repeat(3,1fr);background:#dcefe1;padding:6px;border-radius:9px;box-shadow:0 3px #bed1c2;width:clamp(38px,12vw,60px);aspect-ratio:1}i.off{background:#f5e1d8;box-shadow:0 3px #e6baa7}em{margin:11%;border-radius:100%}em.p{background:#163b31}summary{cursor:pointer}
</style>
<small>YATZYKATEKESEN　 /　 WP21</small><h1>Vågar du spräcka tre ettor?</h1>
<p>Du spelar B. A leder med två poäng och har just skrivit noll. Antingen par eller kåk återstår för A. Du har tretal och kastar före A i sista omgången. Du ser bara totalen.</p>
<article><label for="p">Hur sannolikt är det att A har par kvar?</label>
<section><strong id="pair"></strong><small id="house"></small></section>
<input id="p" type="range" min="0" max="10000" value="5000">
<section><button id="opt">Visa jämvikt</button><button id="half">50 / 50</button></section>
<svg id="chart" viewBox="0 0 530 245" aria-label="A:s matchvärde när B spelar optimalt"></svg>
<small>A:s matchvärde när du svarar optimalt</small><div><b id="v"></b></div>
<p id="loss"></p></article>
<article><h2>Ditt första kast</h2><div id="dice"></div><strong id="move"></strong><p>Om A har par kvar räcker 15 på tretal för säker vinst. Om A har kåk kvar kan dina tre ettor redan räcka eftersom en missad kåk ger noll.</p></article>
<article><details open><summary>Vad är det jag ändrar?</summary><p>Reglaget anger andelen par bland alla gånger A visar noll. Den är lika med A:s blandning när båda valen säkert ger noll i ett fristående försök. I det längre spelet ingår också händer där A frivilligt avstår två poäng.</p><p>Kurvan bygger på 74 linjära segment. Vid jämvikt visas ett svar som skyddar dig även om A byter strategi. Matchvärdet räknar seger som 1 och oavgjort som ½. Y-axeln är förstorad.</p></details></article>
<script>
const [lines,pstar,maximum,w]=DATA,$=id=>document.getElementById(id)
const fmt=(x,k=2)=>(100*x).toFixed(k).replace('.',',')
const X=p=>58+450*p,Y=v=>211-(v-.48)*3000
const select=p=>lines.filter(r=>r[0]<=p).at(-1)
const value=p=>{let [_,a,b]=select(p);return a*p+b*(1-p)}
function show(p){
 let eq=p===pstar,v=value(p),stop=select(p)[3]==='11156'
 $('p').value=Math.round(p*10000);$('pair').textContent='Par '+fmt(p,eq?4:2)+' %';$('house').textContent='Kåk '+fmt(1-p,eq?4:2)+' %'
 let s=''
 for(let i=48;i<=54;i+=2)s+='<path stroke="#d3ddd8" d="M53 '+Y(i/100)+'H515"/><text x="46" y="'+(Y(i/100)+6)+'" text-anchor="end">'+i+' %</text>'
 for(let i=0;i<=100;i+=25)s+='<text x="'+X(i/100)+'" y="238" text-anchor="middle">'+i+'%</text>'
 s+='<polyline stroke="#105542" fill="none" stroke-width="4" points="'+[...lines.map(r=>r[0]),1].map(t=>X(t)+','+Y(value(t))).join(' ')+'"/><path stroke="#bf8d22" stroke-width="2" stroke-dasharray="4 4" d="M'+X(pstar)+' 15V211"/><circle fill="#b43a17" cx="'+X(p)+'" cy="'+Y(v)+'" r="7"/>'
 $('chart').innerHTML='<g font-size="16" fill="#294738">'+s+'</g>'
 $('v').textContent=fmt(v,4)+' %'
 $('loss').textContent=eq?'A har nått sitt högsta garanterade matchvärde.':'A tappar '+fmt(maximum-v,4)+' procentenheter mot jämvikten.'
 $('dice').innerHTML=[1,1,1,5,6].map(n=>'<i class="'+(!eq&&!stop&&n===1?'off':'')+'">'+Array.from({length:9},(_,i)=>'<em class="'+(({1:[4],5:[0,2,4,6,8],6:[0,2,3,5,6,8]})[n].includes(i)?'p':'')+'"></em>').join('')+'</i>').join('')
 $('move').textContent=eq?'Stanna i '+fmt(w)+' % av fallen. Annars behåll 5 och 6 och slå om tre ettor.':stop?'Stanna och ta 3 på tretal.':'Behåll 5 och 6. Slå om alla tre ettorna.'
}
$('p').oninput=e=>show(e.target.value/10000);$('half').onclick=()=>show(.5);$('opt').onclick=()=>show(pstar);show(pstar)
</script></html>
