def digit(s):
 # gain/16 is an unsigned integer in [0,512]. Consume its ten bits MSB first.
 i=s.index('module mask')
 a,b=s[:i],s[i:]
 a=a.replace('input [3:0] phase','input [7:0] slot')
 a=a.replace('reg signed [14:0] sa', '''wire [3:0] phase=slot[7:4];
 wire strobe=slot[3:0]==9;
 reg signed [11:0] partial;
 wire signed [12:0] curval=(slot[3:0]==0?0:($signed(partial)<<<1))+(gain[13-slot[3:0]]?$signed(arg):0);
 wire signed [11:0] clipped=curval>1024?1024:curval< -1024?-1024:curval;
 reg signed [14:0] sa''')
 a=a.replace('always @(posedge clk)begin','always @(posedge clk)if(strobe)begin')
 a=a.replace(' integer pick;',' integer pick;\n always @(posedge clk) partial<=clipped;')
 a=a.replace('newval=norm(arg,gain);','newval=$signed(clipped)<<<1;')
 b=b.replace('[3:0] phase','[7:0] slot').replace('phase==14',"slot==224").replace('phase<=0','slot<=0').replace('phase<=phase+1;',"""slot<=slot[3:0]==9?slot+7:slot+1;""")
 return a+b
