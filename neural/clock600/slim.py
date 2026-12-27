from pathlib import Path
import re
def save(n,s):
 d=Path('d'+n);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
for n in ('','nt','ntnone','ntfirst','ntfew','ntbonus'):
 s=Path('dbasebudget'+n+'/chip.sv').read_text()
 s=s.replace('reg [3:0] credit','reg [1:0] credit').replace('credit<=9','credit<=2').replace('if(outer!=0||credit!=0)begin i<=88;if(outer==0)credit<=credit-1;end\n else i<=84;', 'if(outer==0&&credit!=0)begin credit<=credit-1;i<=84;end else i<=88;')
 save('late'+n,s)
 s=s.replace('n=n+u[a];','').replace('n=0;s=0;', 'n=wr?5:outer[0]+outer[1]+outer[2]+outer[3]+outer[4];s=0;')
 s=s.replace('if(candidate>best||(best==0&&candidate==0))','if(candidate>best||best==0)')
 s=s.replace('if(u[a]>top)top=u[a];','if(u[a]>top)top=u[a];')
 if n=='ntnone':s=s.replace('i<=85;j<=0;','i<=0;j<=0;')
 s=s.replace('total< -32768?0:total>=32768?{W{1\'b1}}:',"(&total[19:15]||!(|total[19:15]))?").replace("{~total[15],total[14:5]};","{~total[15],total[14:5]}:{11{!total[19]}};")
 save('tiny'+n,s)
