from pathlib import Path
import re
def save(n,s):
 d=Path('d'+n);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
for n in ('budget','budgetnt','unlimitednt'):
 s=Path('d'+n+'/chip.sv').read_text()
 s=s.replace('wire [D-1:0] rightop=i==84?peak:(token[4]?-term:term);','wire minus=i!=84&&token[4];wire [D-1:0] rightop=i==84?peak:(term^{20{minus}});').replace('same=leftop+rightop;', 'same=leftop+rightop+minus;')
 # compare magnitudes by bias flipping, simplify saturation
 s=s.replace("total< -32768?0:total>=32768?{W{1'b1}}:(total+32768)>>(16-W)", "total< -32768?0:total>=32768?{W{1'b1}}:{~total[15],total[14:5]}")
 s=s.replace('if(i==85)begin sum<=total;if(j==49)', 'if(i==85)begin sum<=total;if(j==49)')
 save('base'+n,s)
 s=s.replace("outer!=0||credit!=0","outer!=0").replace("1'b1)begin i<=88","outer!=0)begin i<=88").replace("W+13","W+11")
 save('four'+n,s)
