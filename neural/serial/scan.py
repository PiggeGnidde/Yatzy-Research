def scan(s):
 i=s.index(' n=0;k=0;')
 j=s.index(' gain=recip',i)
 s=s[:i]+''' pick=phase>=13?(c<6?c+1:1):(phase+1)>>1;
 n=num;k=top;l=second;f=leader;g=other;s=sum;
 p=k>=2?(l>=2&&g>f?g:f):0;
 q=l>=2?(g>f?f:g):0;
 tr=k>=3?f:0;quad=k>=4?f:0;
 x[59]=pairs*1024;
 '''+s[j:]
 i=s.index('wire [47:0] raw=')
 j=s.index('wire signed [23:0] adjust=',i)
 assert s[j:].startswith('wire signed [23:0] adjust=0;')
 s=s[:i]+'''reg [2:0] num,top,second,leader,other,cur;
 reg [4:0] sum;
 reg [1:0] pairs;
 reg [9:0] key;
 reg has1,has6;
 integer bitid;
 always @* begin
 cur=0;
 for(bitid=0;bitid<5;bitid=bitid+1) if((action[5]||action[bitid])&&dice[3*bitid+:3]==pick)cur=cur+1;
 end
 always @(posedge clk)begin
 if(phase==0)begin
 num<=0;sum<=0;top<=0;second<=0;leader<=0;other<=0;pairs<=0;key<=0;
 end else if(phase<=12&&!phase[0])begin
 num<=num+cur;sum<=sum+mom[4:0];key<={cur[1:0],key[9:2]};
 if(pick==1)has1<=cur!=0;
 if(pick==6)has6<=cur!=0;
 if(cur>=2&&m[pick-1])pairs<=pairs+1;
 if(cur&&cur>=top)begin second<=top;other<=leader;top<=cur;leader<=pick;end
 else if(cur&&cur>=second)begin second<=cur;other<=pick;end
 end
 end
 '''+s[j:]
 return s.replace('u[pick][2:0]','cur').replace('u[pick]','cur').replace('u[ff]','cur').replace('if(pick==f)','if(cur&&cur>=top)').replace('{u[6][1:0],u[5][1:0],u[4][1:0],u[3][1:0],u[2][1:0]}','key').replace('!u[1]','!has1').replace('!u[6]','!has6')
