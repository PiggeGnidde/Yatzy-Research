from pathlib import Path
import re
def save(n,s):
 d=Path('d'+n);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
for n in ('m015fff','m001fff','m000fff'):
 s=Path('d'+n+'/chip.sv').read_text()
 s=s.replace('sig[57]=delta>0;', 'sig[57]=gap>3*left;')
 s=s.replace('integer avail;', 'reg [4:0] avail;').replace('integer gap,left;', 'reg signed [7:0] gap,left;').replace('integer delta;', 'reg signed [7:0] delta;')
 s=s.replace('gap>5*left','gap>($signed(left)+($signed(left)<<<2))').replace('gap>3*left','gap>($signed(left)+($signed(left)<<<1))')
 s=s.replace('if(i==85)begin sum<=total;if(j==49)', 'if(i==85)begin sum<=total;if(j==42)')
 save('w'+n,s)
 t=s.replace('default:sc=u[row+1]*(row+1);',''.join(f'{j}:sc=u[{j+1}]*{j+1};' for j in range(6))+'default:sc=0;')
 save('c'+n,t)
 # one more phase to add adj after corrections using existing adder
 t=t.replace('sum<=sc*512+$signed(adj);','sum<=sc*512;').replace('term=i==85?', 'term=i==85&&j==43?$signed(adj):i==85?').replace('if(j==42)','if(j==43)')
 # token at i85 has output weight sign, force positive for an already signed correction
 t=t.replace('minus=i!=84&&token[4]', 'minus=i!=84&&!(i==85&&j==43)&&token[4]')
 save('a'+n,t)
