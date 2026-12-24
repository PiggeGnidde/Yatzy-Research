import json
genes=[list(map(int,l.split())) for l in open('r128.loop')]
oracle={h+k:a for h,k,a,*_ in map(str.split,open('hands'))}
ev=[round(float(open('tick%d.ev'%i if i!=4 else 'final.ev').readline().split()[3]),2) for i in range(1,13)]
html="""<!doctype html><html lang="sv"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Yatzy · Fyra klocksteg</title>
<style>
*{box-sizing:border-box}body{background:#0b1c28;color:#e5eff6;font:16px/1.5 system-ui;margin:auto;max-width:860px;padding:4vw 16px}article{background:#142c3c;border-radius:16px;padding:18px;margin:12px 0}small,p{color:#b4cbd7}h1,h2,p{margin:5px 0 10px}h2{font-size:19px}strong{font-size:1.55em;display:block;color:#62e1ba}input,select,button{accent-color:#62e1ba;font:inherit;color:inherit;background:#24475b;border:0;border-radius:6px;padding:7px;cursor:pointer}input[type=text]{width:113px;letter-spacing:4px;font-weight:bold;background:#fff;color:#102030}section{display:flex;flex-wrap:wrap;gap:12px;align-items:center}section div{flex:1;min-width:125px}#clocks{display:grid;grid-template-columns:repeat(12,1fr);gap:3px}button{padding:4px 0;font-size:14px}button.active{background:#63e2ba;color:#092332}button i{display:block;background:currentColor;width:42%;margin:4px auto;opacity:.7}canvas{width:100%;margin-top:8px;display:block}b{color:#ffcb78}#rank{display:grid;grid-template-columns:1fr auto;font-variant-numeric:tabular-nums}summary{cursor:pointer}
</style><small>YATZY RESEARCH　/　9 963 NAND2</small><h1>Vad händer på fjärde pulsen?</h1>
<p>Tomt protokoll. Ändra tärningarna och välj när maskinen ska lämna sitt svar. Den byggda kretsen läser alltid av efter fyra steg.</p>
<article><section><label>Tärningar <input id="hand" type="text" inputmode="numeric" maxlength="5" value="65331"></label><select aria-label="Kast" id="roll"><option value="2">Kast 1</option><option value="1">Kast 2</option><option value="0">Kast 3</option></select><label><input type="checkbox" checked id="fb"> Återkoppling</label></section><b id="error"></b></article>
<article id="results"><section><div>Maskinen<strong id="decision"></strong></div><div>Bellman<strong id="teacher"></strong></div></section>
<hr style="border:1px solid #264657"><h2 id="title"></h2><div id="clocks"></div><p id="mean"></p><details><summary>De fem högsta interna värdena</summary><div id="rank"></div><small>Värdena används för att rangordna drag. De anger inte slutpoäng.</small></details>
</article><article id="plot"><h2>110 registerbitar under 12 steg</h2><label>Följ ett drag <select id="track"></select></label><canvas width="1140" height="270" id="grid"></canvas><p>Varje rad visar ett steg. Läs från vänster i 55 par. Grönt betyder 1, blått 0. Den gula ramen visar avläsningen.</p><small>Varje bit får tre signaler och den andra bitens förra värde. Med återkopplingen avstängd ersätts det fjärde värdet med noll. Fördröjda signaler från tidigare par finns kvar. Bellmans facit används enbart för jämförelsen.</small></article>
<script>const genes=GENES,oracle=ORACLE,ev=EVDATA;
ENGINE
const $=id=>document.getElementById(id),label=x=>x[0]==='R'?'Skriv '+['ettor','tvåor','treor','fyror','femmor','sexor','par','två par','tretal','fyrtal','liten stege','stor stege','kåk','chans','Yatzy'][+x.slice(1)]:x==='0'?'Kasta om alla':'Spara '+x;
let t=4,list;
function reset(){
 let h=[...$('hand').value].sort().reverse().join(''),k=+$('roll').value,ok=/^[1-6]{5}$/.test(h);
 $('error').textContent=ok?'':' Ange fem siffror mellan 1 och 6.';
 $('plot').hidden=$('results').hidden=!ok;if(!ok)return;
 list=evaluate(h,k,$('fb').checked);$('teacher').textContent=label(oracle[h+k]);
 $('track').innerHTML='<option value="">Vinnaren vid valt steg</option>'+list.map(o=>'<option value="'+o.key+'">'+label(o.key)+'</option>').join('');show();
}
function show(){
 let w=winner(list,t);$('decision').textContent=label(w.key);
 $('title').textContent='Avläsning efter '+t+' steg';
 let fb=$('fb').checked;
 $('clocks').innerHTML=ev.map((v,i)=>'<button class="'+(t===i+1?'active':'')+'" onclick="t='+(i+1)+';show()">'+(fb?'<i style="height:'+v/3+'px"></i>':'')+(i+1)+'</button>').join('');
 $('mean').textContent=fb?'Staplarna visar medelpoäng för hela spel vid fast avläsning. Steg '+t+' ger cirka '+ev[t-1].toFixed(1).replace('.',',')+' p.':'Utan återkoppling har vi mätt hela spel vid steg 4. Då blir snittet cirka 118,4 p.';
 $('rank').innerHTML=list.slice().sort((a,b)=>b.scores[t]-a.scores[t]).slice(0,5).map(o=>'<span>'+label(o.key)+'</span><span>'+(o.scores[t]/1024).toFixed(3)+'</span>').join('');
 let p=list.find(o=>o.key===$('track').value)||w,c=$('grid').getContext('2d');c.clearRect(0,0,1140,270);c.font='18px monospace';
 p.history.slice(1).forEach((a,i)=>{let y=6+i*22;c.fillStyle='#cee6fa';c.fillText(i+1,4,y+15);a.forEach((v,j)=>{c.fillStyle=v?'#62e1ba':'#295066';c.fillRect(34+10*j, y, j%2?6:9,16)})});c.lineWidth=2;c.strokeStyle='#ffcb78';c.strokeRect(2,3+22*(t-1),1136,22)
}
for(let id of ['hand','roll','fb'])$(id).oninput=reset;$('track').onchange=show;reset()
</script></html>"""
open('Yatzy-Loop.html','w').write(html.replace('GENES',json.dumps(genes)).replace('ORACLE',json.dumps(oracle)).replace('EVDATA',json.dumps(ev)).replace('ENGINE',open('engine.js').read()))
