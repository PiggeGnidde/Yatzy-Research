from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
def sub(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
sub('FOUR1 · BELLMAN','FOUR1 v6 · BELLMAN')
sub('function decide(d,mask,upper,rolls)','function decide(d,mask,upper,rolls,residual=false,midrow=false)')
sub('n*4096+(n===4?s:u.slice(1)','n*1024+(n===4?s:u.slice(2)')
sub('value=signed(value)','value=signed(value)+(residual?forestValue(m,mask,r,u,wr,c,first,rolls,n,k,l,f,g,s,hits,tot,rows,ww,mar,score,midrow):0)')
sub('activate(v)*W[3392+j]','activate(v)*(W[3392+j]+(residual?(j===5||j===15?1:j===18?-1:0):0))')
sub('</style>' ,'''header{flex-wrap:wrap;gap:6px}.toggles{display:flex;gap:1em;font-size:.88em;color:#93ead8}.toggles input{accent-color:#71efc5}.toggles label{cursor:pointer}.entry{grid-template-columns:26% 1fr 19%}.entry strong{white-space:nowrap} @media(max-width:850px){.toggles{order:3;width:100%;justify-content:center}.entry strong{font-size:.86em}}</style>''')
sub('<button id="restart">','''<div class="toggles"><label><input id="end4" type="checkbox" checked>End4</label><label><input id="hold" type="checkbox" checked>End4-Hold</label><label><input id="res" type="checkbox" checked>Residual</label><label><input id="mid" type="checkbox" checked>Radval</label></div><button id="restart">''')
data=''.join('const '+n+'=['+','.join('0x'+x for x in Path(f+'.hex').read_text().split())+'];\n' for n,f in [('rf','res'),('edges','edges'),('pack','hands'),('bonus','bonus')])
sub('function fresh(){',data+'const [meta,basic,lows]='+Path('pack.json').read_text()+';\n'+Path('player.js').read_text()+"""
function lock(on){for(let id of ['end4','hold','res'])$(id).disabled=on;$('mid').disabled=on||!$('res').checked}
$('res').onchange=()=>lock(false)\nfunction fresh(){lock(false);""")
sub('function roll(){',"function roll(){if(mask())lock(true);")
sub('ai=decide(d,m,u,left)[0]', 'base=decide(d,m,u,left)[0],bot=player(d,m,u,left),ai=bot[0]')
sub('h.report={who,','h.report={base:label(d,base),source:bot[2],changed:base!==ai,rawLoss:o.loss(base),who,')
sub("compareLine('Four1',r.bot,r.shadow)","(r.changed?compareLine('Four1',r.base,r.rawLoss):'')+compareLine(r.source,r.bot,r.shadow)")
sub('let [a,v]=decide(dice','let [a,v,src]=player(dice')
sub("log='choice = '","log=src+' · choice = '")
sub("||'Inga beslut ännu.'","""||'Inga beslut ännu.'
 const fixes=reports().filter(r=>r.changed),gain=fixes.reduce((s,r)=>s+r.rawLoss-r.shadow,0)
 $('review').insertAdjacentHTML('afterbegin','<p>'+fixes.length+' ändrade beslut · '+fmt(Math.abs(gain))+' p '+(gain>=0?'lägre':'högre')+' förlust än grundmodellen på samma lägen.</p>')""")
sub('Förlust i poäng till höger','Välj tillägg före första kastet. End4 styr sista kastet och End4-Hold de två första vid högst fyra öppna rader om bonusen är avgjord eller högst två sifferrader återstår. Radval förstärker Residual på sista kastet med minst fem rader kvar. Vid ändrat val visas även grundmodellen.<br>Förlust i poäng till höger')
sub('Four1 på samma lägen','AI på samma lägen')
sub('referensfall godkända','referensfall för grundmodellen godkända')
Path(sys.argv[2]).write_text(s)
