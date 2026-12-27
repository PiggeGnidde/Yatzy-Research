from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
def sub(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
sub('<button id="restart">','<label style="cursor:pointer"><input id="end4" type="checkbox" checked> End4 · slutspel</label><button id="restart">')
sub('function fresh(){',"""const endROM=["""+','.join('0x'+x for x in Path('offset.hex').read_text().split())+"""];
"""+Path('player.js').read_text()+"""
function fresh(){$('end4').disabled=false;""")
sub('function roll(){',"function roll(){if(mask())$('end4').disabled=true;")
sub('ai=decide(d,m,u,left)[0]', 'base=decide(d,m,u,left)[0],ai=player(d,m,u,left)[0]')
sub('h.report={who,','h.report={base:label(d,base),changed:base!==ai,rawLoss:o.loss(base),who,')
sub("compareLine('Four1',r.bot,r.shadow)","(r.changed?compareLine('Four1',r.base,r.rawLoss):'')+compareLine(r.changed?'End4':'Four1',r.bot,r.shadow)")
sub('let [a,v]=decide(dice','let [a,v]=player(dice')
sub('(internt värde)','(Four1:s grundvärde)')
sub("const groups=new Map()", """const groups=new Map()""")
sub("||'Inga beslut ännu.'","""||'Inga beslut ännu.'
 const fixes=reports().filter(r=>r.changed)
 $('review').insertAdjacentHTML('afterbegin','<p>End4 · '+fixes.length+' ändrade radval · '+fmt(fixes.reduce((s,r)=>s+r.rawLoss-r.shadow,0))+' p lägre Bellmanförlust på just dessa lägen.</p>')""")
sub('Förlust i poäng till höger','Välj End4 före första kastet. Vid sista kastet med högst fyra rader kvar och avgjord bonus visas båda valen om End4 ändrar Four1:s beslut.<br>Förlust i poäng till höger')
Path(sys.argv[2]).write_text(s)
