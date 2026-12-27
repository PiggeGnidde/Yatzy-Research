from pathlib import Path
src=Path('dprune/chip.sv').read_text()
for h in (12,22,26):
 s=src.replace('n=n+u[a];','').replace('n=0;s=0;','n=wr?5:outer[0]+outer[1]+outer[2]+outer[3]+outer[4];s=0;').replace('if(u[a]>top)top=u[a];','if(u[a]>=2)top=1;').replace('top==1&&!u','top==0&&!u').replace('sc=top==5?50:0;', 'sc=(u[1]==5||u[2]==5||u[3]==5||u[4]==5||u[5]==5||u[6]==5)?50:0;').replace('sig[51:49]=top;', 'sig[51:49]={quad!=0,p!=0&&quad==0,(tr!=0&&quad==0)||(p==0&&n!=0)};')
 s=s.replace('sig[57]=delta>0;', 'sig[57]=gap>3*left;').replace('integer avail;', 'reg [4:0] avail;').replace('integer gap,left;', 'reg signed [7:0] gap,left;').replace('integer delta;', 'reg signed [7:0] delta;')
 s=s.replace('default:sc=u[row+1]*(row+1);',''.join(f'{j}:sc=u[{j+1}]*{j+1};' for j in range(6))+'default:sc=0;')
 rules=''
 for j,line in enumerate(Path('first.extra').read_text().splitlines()[:h-12]):
  a,b,c,op,v=map(int,line.split())
  rules+=f"{50+j}:tweak=(!wr&&rolls==2&&((8'd{op} >> {{sig[{a}],sig[{b}],sig[{c}]}})&1))?{v}:0;\n"
 s=s.replace('default:tweak=0;',rules+'default:tweak=0;').replace('if(j==49)',f'if(j=={h+37})')
 for kind in (0,1):
  if kind:s=s.replace('total=base+(token[4]?-term:term);','total=base+(term^{20{token[4]}})+token[4];')
  d=Path('dr'+str(h)+str(kind));d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
