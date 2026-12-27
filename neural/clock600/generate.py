from pathlib import Path
src=Path('adaptive/d16-5/chip.sv').read_text()
def save(name,s):
 d=Path('d'+name);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
for lim in (2,3,4,5):
 s=src.replace('reg [2:0] digits,rem;','reg [2:0] digits;wire [2:0] rem=h[2:0];').replace('reg [4:0] steps;', 'wire [4:0] steps=j[4:0];').replace('rem<=','h<=').replace('steps<=','j<=')
 s=s[:s.index(' else if(outer==30&&rolls')]+s[s.index(' else outer<=outer+1;'):]
 s=s[:s.index(' if(review&&!wr')]+f""" if(rolls==1&&!wr&&!inner&&n>={5-lim})i<=88;
 else begin
"""+s[s.index(' if(candidate>best||'):]
 s=s.replace('W+13',f'W+{(6**lim).bit_length()}')
 # reuse adder for expected-value accumulation
 s=s.replace('wire signed [19:0] total=base+(token[4]?-term:term);',"""wire [D-1:0] leftop=i==84?acc:base;
wire [D-1:0] rightop=i==84?peak:(token[4]?-term:term);
wire [D-1:0] same=leftop+rightop;
wire signed [19:0] total=same;""").replace('acc<=acc+peak','acc<=same') if lim>=4 else s
 if lim==3:
  s=s.replace('wire signed [19:0] total=base+(token[4]?-term:term);',"""wire [19:0] leftop=i==84?acc:base;
wire [19:0] rightop=i==84?peak:(token[4]?-term:term);
wire [19:0] same=leftop+rightop;
wire signed [19:0] total=same;""").replace('acc<=acc+peak','acc<=same')
 save('s'+str(lim),s)
 if lim==5:
  s=s.replace('reg inner,review,closegap;', 'reg inner,review,closegap;reg [3:0] credit;').replace('if(rst)i<=127;','if(rst)begin i<=127;credit<=9;end').replace('if(rolls==1&&!wr&&!inner&&n>=0)i<=88;',"""if(rolls==1&&!wr&&!inner&&(outer!=0||(credit!=0&&direct>=960)))begin
 if(outer==0)credit<=credit-1;
 i<=88;end""")
  save('clock',s)
 if lim==3:
  skip=Path('forward960/dE/chip.sv').read_text().split('if(i<80)begin h<=total;')[-1].split('else if(i==80)')[0]
  s=s.replace('i<=i+1;end\n else if(i==80)',skip+'else if(i==80)')
  save('quick',s)
