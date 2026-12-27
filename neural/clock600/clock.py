from pathlib import Path
import re
def save(name,s):
 d=Path('d'+name);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
for mode in ['budget','short','unlimited']:
 s=Path('dclock/chip.sv').read_text()
 s=re.sub(r'^\d+:tweak=.*rolls==1.*$','',s,flags=re.M)
 s=s.replace('if(wr&&!m[row])i<=84;',"""if(rolls==1&&!wr)begin
 if(outer!=0||credit!=0)begin i<=88;if(outer==0)credit<=credit-1;end
 else i<=84;end
 else if(wr&&!m[row])i<=84;""")
 s=s[:s.index(' if(rolls==1&&!wr&&!inner')]+s[s.index(' if(candidate>best||'):]
 s=s.replace('inner<=0;i<=84;end','inner<=0;i<=84;')
 if mode=='short':
  s=s.replace('outer!=0||credit!=0','n>=2').replace('W+13','W+8').replace('wire [D-1:0] leftop','wire [19:0] leftop').replace('wire [D-1:0] rightop','wire [19:0] rightop').replace('wire [D-1:0] same','wire [19:0] same')
 if mode!='budget':
  if mode=='unlimited':s=s.replace('outer!=0||credit!=0',"1'b1")
  skip=Path('forward960/dE/chip.sv').read_text().split('if(i<80)begin h<=total;')[-1].split('else if(i==80)')[0]
  s=s.replace('i<=i+1;end\n else if(i==80)',skip+'else if(i==80)')
 save(mode,s)
 s=s.replace('||(candidate==best&&key<tiekey)','').replace('if(candidate>best)', 'if(candidate>best||(best==0&&candidate==0))')
 save(mode+'nt',s)
