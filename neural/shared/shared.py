import sys,subprocess
first,size,share=map(int,sys.argv[1:])
s=subprocess.check_output([sys.executable,'adaptive.py','16',str(size)],text=True)
s=s.replace('localparam MARGIN=16;',f"wire [10:0] MARGIN=rolls==2?{first}:16;")
s=s.replace('outer==30&&rolls==1','outer==30&&rolls!=0')
i=s.index('localparam E=');j=s.index('wire signed [19:0] src')
s=s[:i]+s[i:j].replace('rolls==2','(rolls==2&&!inner)').replace('rolls==1','(rolls==1||inner)')+s[j:]
s=s.replace("wire [5:0] action=inner&&i!=87?{2'b10,slot}:","wire [5:0] action=inner&&i!=87?scan:").replace('reg [3:0] slot;', '''reg [5:0] scan;
wire [3:0] slot=scan[3:0];''')
s=s.replace('slot<=0;', "scan<=32;").replace('slot<=slot+1;', 'scan<=scan+1;')
s=s.replace('inner<=1;', 'inner<=1;scan<=rolls==2?0:32;')
s=s.replace('if(wr&&slot!=14)', 'if(inner&&!wr)scan<=scan==30?32:scan+1;else if(wr&&slot!=14)')
s=s.replace('scan<=32;draw<=advance;', 'scan<=carry?32:rolls==2?0:32;draw<=advance;')
s=s.replace('scan<=32;sampleid<=sampleid+1;', 'scan<=sampleid==(digits==1?5:35)?32:rolls==2?0:32;sampleid<=sampleid+1;')
if share:
 s=s.replace('digits,rem;', 'digits;wire [2:0] rem=h[2:0];').replace('reg [4:0] steps;', 'wire [4:0] steps=j[4:0];')
 s=s.replace('steps<=','j<=').replace('rem<=','h<=')
 s=s.replace('reg [D-1:0] acc;', 'reg [D-1:0] acc;')
 if size==5:
  s=s.replace('wire signed [19:0] total=base+(token[4]?-term:term);',"""wire [23:0] shared_sum=(i==89?acc:{{4{base[19]}},base})+(i==89?{13'd0,peak}:token[4]? -{{4{term[19]}},term}:{{4{term[19]}},term});
 wire signed [19:0] total=shared_sum[19:0];""")
  s=s.replace('else if(inner)begin\n acc<=acc+peak;', 'else if(inner)i<=89;\n else if(wr)begin done<=1;i<=127;end\n else if(outer==30&&rolls!=0&&!review&&closegap)begin\n review<=1;leader<=best;outer<=0;best<=0;tiekey<=\'1;end\n else outer<=outer+1;\n end else if(i==89)begin i<=83;\n acc<=shared_sum;')
  i=s.index('end end\n else if(wr)begin done',s.index('acc<=shared_sum;'))
  j=s.index(' end else if(i==86)',i)
  s=s[:i]+'end\n'+s[j:]
print(s)
