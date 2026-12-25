module encoder(output signed [8:0] addend,input signed [20:0] curval,output [2:0] correction,input clk,input [7:0] slot,input [14:0] dice,m,input [6:0] upper,input [1:0] rolls,input [5:0] action,input [5:0] index,
output reg signed [15:0] feature,output reg signed [23:0] prior,output reg [13:0] rankkey);
function automatic signed [15:0] recip(input integer a); begin case(a)
0:recip=8192;
1:recip=3664;
2:recip=1984;
3:recip=1792;
4:recip=1344;
5:recip=1280;
6:recip=1120;
7:recip=1088;
8:recip=1024;
9:recip=992;
10:recip=912;
11:recip=896;
12:recip=816;
13:recip=800;
14:recip=752;
15:recip=752;
16:recip=816;
17:recip=800;
18:recip=752;
19:recip=752;
20:recip=704;
21:recip=688;
22:recip=656;
23:recip=656;
24:recip=640;
25:recip=624;
26:recip=608;
27:recip=608;
28:recip=576;
29:recip=576;
30:recip=560;
31:recip=544;
32:recip=688;
33:recip=672;
34:recip=640;
35:recip=640;
36:recip=608;
37:recip=608;
38:recip=576;
39:recip=576;
40:recip=560;
41:recip=560;
42:recip=544;
43:recip=544;
44:recip=528;
45:recip=512;
46:recip=512;
47:recip=496;
48:recip=528;
49:recip=512;
50:recip=512;
51:recip=496;
52:recip=496;
53:recip=480;
54:recip=480;
55:recip=480;
56:recip=464;
57:recip=464;
58:recip=448;
59:recip=448;
60:recip=448;
61:recip=432;
62:recip=432;
63:recip=432;
default:recip=0; endcase end endfunction
function automatic signed [15:0] root(input integer a); begin case(a)
0:root=0;
1:root=128;
2:root=256;
3:root=288;
4:root=384;
5:root=416;
6:root=448;
7:root=480;
8:root=512;
9:root=544;
10:root=576;
11:root=576;
12:root=640;
13:root=640;
14:root=704;
15:root=704;
16:root=640;
17:root=640;
18:root=704;
19:root=704;
20:root=736;
21:root=768;
22:root=800;
23:root=800;
24:root=832;
25:root=832;
26:root=864;
27:root=864;
28:root=896;
29:root=928;
30:root=928;
31:root=960;
32:root=768;
33:root=768;
34:root=800;
35:root=832;
36:root=864;
37:root=864;
38:root=896;
39:root=896;
40:root=928;
41:root=928;
42:root=960;
43:root=960;
44:root=992;
45:root=1024;
46:root=1024;
47:root=1056;
48:root=992;
49:root=1024;
50:root=1024;
51:root=1056;
52:root=1056;
53:root=1088;
54:root=1088;
55:root=1120;
56:root=1120;
57:root=1120;
58:root=1152;
59:root=1152;
60:root=1184;
61:root=1184;
62:root=1216;
63:root=1216;
default:root=0; endcase end endfunction
function automatic signed [15:0] divn(input integer a); begin case(a)
0:divn=0;
1:divn=1024;
2:divn=512;
3:divn=352;
4:divn=256;
5:divn=192;
6:divn=160;
7:divn=160;
8:divn=128;
9:divn=128;
10:divn=96;
11:divn=96;
12:divn=96;
13:divn=64;
14:divn=64;
15:divn=64;
default:divn=0; endcase end endfunction
function automatic signed [15:0] tenth(input integer a); begin case(a)
0:tenth=0;
1:tenth=96;
2:tenth=192;
3:tenth=320;
4:tenth=416;
5:tenth=512;
6:tenth=608;
7:tenth=704;
8:tenth=832;
9:tenth=928;
10:tenth=1024;
11:tenth=1120;
12:tenth=1216;
13:tenth=1344;
14:tenth=1440;
15:tenth=1536;
16:tenth=1632;
17:tenth=1728;
18:tenth=1856;
19:tenth=1952;
20:tenth=2048;
21:tenth=2144;
22:tenth=2240;
23:tenth=2368;
24:tenth=2464;
25:tenth=2560;
26:tenth=2656;
27:tenth=2752;
28:tenth=2880;
29:tenth=2976;
30:tenth=3072;
default:tenth=0; endcase end endfunction
function automatic signed [15:0] fifth(input integer a); begin case(a)
0:fifth=0;
1:fifth=192;
2:fifth=416;
3:fifth=608;
4:fifth=832;
5:fifth=1024;
6:fifth=1216;
7:fifth=1440;
8:fifth=1632;
9:fifth=1856;
10:fifth=2048;
11:fifth=2240;
12:fifth=2464;
13:fifth=2656;
14:fifth=2880;
15:fifth=3072;
16:fifth=3264;
17:fifth=3488;
18:fifth=3680;
19:fifth=3904;
20:fifth=4096;
21:fifth=4288;
22:fifth=4512;
23:fifth=4704;
24:fifth=4928;
default:fifth=0; endcase end endfunction
function automatic signed [15:0] over36(input integer a); begin case(a)
0:over36=0;
1:over36=32;
2:over36=64;
3:over36=96;
4:over36=128;
5:over36=128;
6:over36=160;
7:over36=192;
8:over36=224;
9:over36=256;
10:over36=288;
11:over36=320;
12:over36=352;
13:over36=384;
14:over36=384;
15:over36=416;
16:over36=448;
17:over36=480;
18:over36=512;
19:over36=544;
20:over36=576;
21:over36=608;
22:over36=640;
23:over36=640;
24:over36=672;
25:over36=704;
26:over36=736;
27:over36=768;
28:over36=800;
29:over36=832;
30:over36=864;
31:over36=896;
32:over36=896;
33:over36=928;
34:over36=960;
35:over36=992;
36:over36=1024;
37:over36=1056;
38:over36=1088;
39:over36=1120;
40:over36=1152;
41:over36=1152;
42:over36=1184;
43:over36=1216;
44:over36=1248;
45:over36=1280;
46:over36=1312;
47:over36=1344;
48:over36=1376;
49:over36=1408;
50:over36=1408;
51:over36=1440;
52:over36=1472;
53:over36=1504;
54:over36=1536;
55:over36=1568;
56:over36=1600;
57:over36=1632;
58:over36=1664;
59:over36=1664;
60:over36=1696;
61:over36=1728;
62:over36=1760;
63:over36=1792;
64:over36=1824;
65:over36=1856;
66:over36=1888;
67:over36=1920;
68:over36=1920;
69:over36=1952;
70:over36=1984;
71:over36=2016;
72:over36=2048;
73:over36=2080;
74:over36=2112;
75:over36=2144;
76:over36=2176;
77:over36=2176;
78:over36=2208;
79:over36=2240;
80:over36=2272;
81:over36=2304;
82:over36=2336;
83:over36=2368;
84:over36=2400;
85:over36=2432;
86:over36=2432;
87:over36=2464;
88:over36=2496;
89:over36=2528;
90:over36=2560;
91:over36=2592;
92:over36=2624;
93:over36=2656;
94:over36=2688;
95:over36=2688;
96:over36=2720;
97:over36=2752;
98:over36=2784;
99:over36=2816;
100:over36=2848;
101:over36=2880;
102:over36=2912;
103:over36=2944;
104:over36=2944;
105:over36=2976;
106:over36=3008;
107:over36=3040;
108:over36=3072;
109:over36=3104;
110:over36=3136;
111:over36=3168;
112:over36=3200;
113:over36=3200;
114:over36=3232;
115:over36=3264;
116:over36=3296;
117:over36=3328;
118:over36=3360;
119:over36=3392;
120:over36=3424;
121:over36=3456;
122:over36=3456;
123:over36=3488;
124:over36=3520;
125:over36=3552;
126:over36=3584;
127:over36=3616;
128:over36=3648;
129:over36=3680;
130:over36=3712;
131:over36=3712;
132:over36=3744;
133:over36=3776;
134:over36=3808;
135:over36=3840;
136:over36=3872;
137:over36=3904;
138:over36=3936;
139:over36=3968;
140:over36=3968;
141:over36=4000;
142:over36=4032;
143:over36=4064;
144:over36=4096;
default:over36=0; endcase end endfunction

function automatic signed [15:0] norm(input signed [8:0] arg,input signed [14:0] scale);
 integer a; begin a=(arg*scale+4)>>>3;norm=a>2048?2048:a< -2048?-2048:a;end
endfunction
wire [3:0] phase=slot[7:4];
 wire strobe=slot[3:0]==9;

 assign addend=gain[13-slot[3:0]]?arg:0;
 wire signed [11:0] clipped=curval>1024?1024:curval< -1024?-1024:curval;
 reg signed [14:0] sa,sb;reg signed [13:0] ta,tb;reg signed [12:0] hh,writeNorm;
 reg [9:0] sq;
 reg [7:0] lin;
 reg [4:0] wt;
 reg [2:0] cnt;
 reg [2:0] reached;reg two;
 reg [22:0] mom;
 always @* begin case({pick[2:0],u[pick][2:0]})
 9:mom={10'd1,8'd1,5'd1};
10:mom={10'd4,8'd2,5'd2};
11:mom={10'd9,8'd3,5'd3};
12:mom={10'd16,8'd4,5'd4};
13:mom={10'd25,8'd5,5'd5};
17:mom={10'd4,8'd4,5'd2};
18:mom={10'd16,8'd8,5'd4};
19:mom={10'd36,8'd12,5'd6};
20:mom={10'd64,8'd16,5'd8};
21:mom={10'd100,8'd20,5'd10};
25:mom={10'd9,8'd9,5'd3};
26:mom={10'd36,8'd18,5'd6};
27:mom={10'd81,8'd27,5'd9};
28:mom={10'd144,8'd36,5'd12};
29:mom={10'd225,8'd45,5'd15};
33:mom={10'd16,8'd16,5'd4};
34:mom={10'd64,8'd32,5'd8};
35:mom={10'd144,8'd48,5'd12};
36:mom={10'd256,8'd64,5'd16};
37:mom={10'd400,8'd80,5'd20};
41:mom={10'd25,8'd25,5'd5};
42:mom={10'd100,8'd50,5'd10};
43:mom={10'd225,8'd75,5'd15};
44:mom={10'd400,8'd100,5'd20};
45:mom={10'd625,8'd125,5'd25};
49:mom={10'd36,8'd36,5'd6};
50:mom={10'd144,8'd72,5'd12};
51:mom={10'd324,8'd108,5'd18};
52:mom={10'd576,8'd144,5'd24};
53:mom={10'd900,8'd180,5'd30};
default:mom=0;endcase end
 always @(posedge clk)if(strobe)begin
 if(phase==0)begin sq<=0;lin<=0;wt<=0;cnt<=0;two<=0;reached<=0;end
 else if(phase<=12&&phase[0]&&m[pick-1])begin
 sq<=sq+mom[22:13];lin<=lin+mom[12:5];wt<=wt+mom[4:0];cnt<=cnt+u[pick];
 two<=two||u[pick]>=2;reached<=reached+(r>0&&mom[4:0]>=r);
 end end
 reg signed [14:0] gain,writeGain;
 reg signed [8:0] arg;
 reg signed [13:0] diff;reg signed [12:0] newval;
 integer pick;
 
 always @(posedge clk)if(strobe)begin
 if(phase==0)begin hh<=r==0?2048:!live?-2048:newval;sa<=0;sb<=0;ta<=0;tb<=0;end
 else if(phase==13&&action[5])ta<=newval;else if(phase==14&&action[5])tb<=curval;
 else if(phase<=12)begin
 if(phase[0])begin sa<=sa+diff;if(pick==f)ta<=diff;end
 else begin sb<=sb+diff;if(pick==f)tb<=diff;end
 end
 end
 reg signed [3:0] u[0:6]; reg signed [15:0] x[0:63],a[0:6],b[0:6],scale[0:6];
reg signed [3:0] n,k,l,f,g,y,p,q,tr,quad;reg signed [6:0] s,hits,tot,ww,r,rows;integer i,j,mult,twos,delta,ff,mar,h,c,sc,base,sm,lc,live,hit,dead;
reg wr,first,solo,mono,openface;
wire [47:0] raw={wr&&c<6?u[ff][2:0]:3'd0,wr,wr?action[3:0]:4'd0,!wr&&first,wr?18'd0:{u[6][2:0],u[5][2:0],u[4][2:0],u[3][2:0],u[2][2:0],u[1][2:0]},r[5:0],m};
wire [63:0] lut0=64'h1020020000800220;
wire [5:0] key0={(raw[3]&!raw[17]),raw[4],((!(raw[5]&raw[18]))&raw[2]),(!raw[45]|raw[27]),raw[17],(raw[44]|raw[47])};
wire [63:0] lut1=64'h0000010020000002;
wire [5:0] key1={raw[24],(!raw[38]&raw[30]),(!raw[44]|raw[27]),raw[39],raw[31],(!raw[22]|(raw[25]&raw[31]))};
wire [63:0] lut2=64'h0000000000330600;
wire [5:0] key2={(raw[14]&raw[45]),raw[21],(raw[44]|raw[10]),(raw[9]&raw[21]),(!(raw[21]^raw[22])),(raw[0]|raw[11])};
wire signed [23:0] adjust=0;
 wire [63:0] lut3=64'h0000000a01002000;
wire [5:0] key3={raw[34],(raw[10]&raw[36]),(raw[21]|!raw[6]),raw[37],raw[2],(!((raw[7]|raw[10])&raw[36]))};
assign correction=lut3[key3]+lut0[key0]+lut1[key1]+lut2[key2];
always @* begin
 wr=action[5];first=rolls==2; c=action[3:0];
 r=upper>=63?0:63-upper;
 rows=0; for(i=0;i<15;i=i+1)rows=rows+m[i];
 ww=0; for(i=1;i<=6;i=i+1)if(m[i-1])ww=ww+i;
 mar=6*ww-2*r+1;
 live=(r>0&&r<=5*ww);
 h=hh;
 for(i=0;i<64;i=i+1)x[i]=0;
 x[0]=1024;x[1]=tenth(rows);x[2]=divn(rows);x[3]=root(m[5:0]);x[4]=h;x[5]=live*1024;
 for(i=6;i<15;i=i+1)x[i]=m[i]*1024;
 n=0;k=0;l=0;f=0;g=0;s=0;hits=0;tot=0;sm=0;lc=0;p=0;q=0;tr=0;quad=0;
 u[0]=0;a[0]=0;b[0]=0;scale[0]=0;
 for(i=1;i<=6;i=i+1)begin
   u[i]=0;
   for(j=0;j<5;j=j+1)if((wr||action[j])&&dice[3*j+:3]==i)u[i]=u[i]+1;
   y=u[i];n=n+y;s=s+i*y;
   if(y>0)begin
    if(y>=k)begin l=k;g=f;k=y;f=i;end else if(y>=l)begin l=y;g=i;end
    if(y>=2)begin q=p;p=i;end
    if(y>=3)tr=i;
    if(y>=4)quad=i;
   end
   scale[i]=recip(m[5:0] & ~(1<<(i-1)));
   a[i]=norm(mar+2*(y-1)*i,scale[i])-h;
   b[i]=norm(mar+2*(y-2)*i,scale[i])-h;
   if(y!=0&&m[i-1])begin
    hits=hits+y;tot=tot+y*i;
    sm=sm+i*i*y;lc=lc+i*i*y*y;
    x[58]=x[58]+a[i];x[61]=x[61]+b[i];
    x[59]=x[59]+(y>=2)*1024;x[60]=0;
   end
 end
 pick=phase>=13?(c<6?c+1:1):(phase+1)>>1;
 gain=recip(phase==0?m[5:0]:(m[5:0]&~(1<<(pick-1))));
 arg=phase==14?pick:phase==0?mar:mar+2*(u[pick]-(phase>=13?3:phase[0]?1:2))*pick;
 newval=$signed(clipped)<<<1;
 diff=pick>0&&pick<=6&&u[pick]&&m[pick-1]?newval-h:0;
  x[58]=sa;x[61]=sb;lc=sq;sm=lin;hits=cnt;tot=wt;
 x[60]=0;
 rankkey={1'b0,n[2:0],(n==4?{5'd0,s[4:0]}:{u[6][1:0],u[5][1:0],u[4][1:0],u[3][1:0],u[2][1:0]})};
 solo=k<=1;mono=n==k&&k>0;openface=f>0&&m[f-1];
 delta=(s-4*n)*256;
 ff=c+1;mult=0;twos=0;sc=0;base=0;hit=0;dead=0;
 if(wr)begin
  rankkey={1'b1,9'd0,action[3:0]};
  for(i=15;i<64;i=i+1)x[i]=0;
  x[15]=1024;
  if(c<6)begin
   y=u[ff];sc=y*ff;
   base=3072*ff;
   hit=sc>=r;dead=r>sc+5*(ww-ff);
   x[16]=1024;x[17]=ff*256;
   x[18]=hit?2048:dead?-2048:ta;
   x[19]=(y-3)*ff*128;x[20]=(gain+2)>>>2;x[21]=hit*1024;
   x[45]=x[18]-h;x[46]=(y-3)*1024;x[47]=y>3?(y-3)*ff*256:0;
   x[48]=tb;x[49]=(r>0&&hit)*1024;x[50]=dead*1024;
   x[51]=(gain==8192)*1024;x[52]=live?x[45]:0;x[53]=(r==0)*1024;
  end else begin
   for(i=6;i<15;i=i+1)x[16+i]=(c==i)*1024;
   case(c)
   6:begin sc=2*p;base=6144;end
   7:begin sc=q?2*(p+q):0;base=10240;end
   8:begin sc=3*tr;base=9216;end
   9:begin sc=4*quad;base=12288;end
   10:begin sc=solo&&!u[6]?15:0;base=7680;end
   11:begin sc=solo&&!u[1]?20:0;base=10240;end
   12:begin sc=tr&&q?s:0;base=12800;end
   13:begin sc=s;base=17920;end
   14:sc=k==5?50:0;
   endcase
  end
 end else begin
  x[16]=mono*1024;x[17]=mono&&k>=2&&m[14]?1024<<(k-2):0;
  x[18]=m[13]?delta:0;x[19]=m[6]&&k&&f>3?(k>=2?1024:256)*(f-3):0;
  x[20]=m[7]&&k<=2?(f+g-7)*l*256:0;x[21]=m[12]&&n==k+l&&k<=3?l*(f+g-6)*256:0;
  mult=k>1?fifth((k-1)*f):0;x[22]=m[8]?mult:0;x[23]=m[9]?mult:0;
  twos=k==2&&l==2;x[24]=twos&&m[7]?1024:0;x[25]=solo?(m[10]+m[11])*1024:0;
  x[26]=m[12]&&n==k+l&&k==3?(l+1)*(f-3)*256:0;
  x[27]=k==1&&n==1&&m[6]&&f>4?(f-4)*1024:0;
  x[28]=m[14]&&k>=3&&mono?(k==3?1024:3072):0;
  x[29]=m[7]&&twos?(f+g-7)*1024:0;
  x[30]=first?tenth(s):-tenth(s);x[31]=first*1024;x[32]=n*512;x[33]=delta;
  x[34]=k*1024;x[35]=(twos&&m[12])*1024;x[36]=k*f*128;x[37]=k==1?(f-4)*512:0;
  x[38]=solo&&!u[6]&&m[10]?(n==4?3072:n==3?1024:0):0;
  x[39]=solo&&!u[1]&&m[11]?(n==4?3072:n==3?1024:0):0;
  x[40]=hits*1024;x[41]=tot*128;x[42]=openface?k*1024:0;x[43]=openface?k*f*128:0;
  x[44]=openface?tb:0;x[45]=solo?delta:0;x[46]=m[13]&&first?delta:0;
  x[47]=m[14]&&k>=2&&mono&&first?(k==2?1024:2048):0;
  x[48]=m[7]&&k<=2&&l==1?(f+g-7)*1024:0;x[49]=m[7]&&k==2?(f-3)*1024:0;
  x[50]=m[12]&&n==k+l&&k<=3?(k+l-2)*1024:0;
  x[51]=(solo&&n>=2&&!u[6]&&m[10]&&first)*1024;x[52]=(solo&&n>=2&&!u[1]&&m[11]&&first)*1024;
  x[53]=m[7]&&k+l==n&&l==1?(f+g-7)*1024:0;
  x[54]=(mono&&openface)*1024;x[55]=first?x[54]:0;x[56]=n==0?1024:0;
  x[58]=(2*$signed(x[41])+1*$signed(x[61]))>>>2;x[57]=lc*16;x[62]=over36(sm);x[63]=mono&&openface?ta:0;
 end

 
 for(i=0;i<64;i=i+1)x[i]=((x[i]+16)>>>5)<<<5;
 feature=x[index];
end
always @* prior=sc*1024-base+adjust;
endmodule
module mask(input clk,go,input [2:0] bitpos,input [1:0] layer,input [4:0] unitid,outid,input [5:0] index,output reg [3:0] token,output busy);
 wire [4:0] row=layer==0?unitid:layer==1?outid:5'd21;
 reg [2:0] phase;
 reg [6:0] state;
 assign busy=phase!=4;
 always @(posedge clk)begin
 if(go||bitpos==6)phase<=0;
 else if(busy)begin
 phase<=phase+1;
 if(!phase)state<={|layer,row};
 else state<=(state<<1)^(state[6]?27:0);
 end
 end
 wire [6:0] key=state^index;
 always @* begin case(key)
0:token=14;
1:token=1;
2:token=15;
3:token=3;
4:token=14;
5:token=9;
6:token=3;
7:token=7;
8:token=3;
9:token=14;
10:token=14;
11:token=15;
12:token=2;
13:token=11;
14:token=6;
15:token=14;
16:token=1;
17:token=10;
18:token=1;
19:token=11;
20:token=7;
21:token=14;
22:token=3;
23:token=1;
24:token=11;
25:token=2;
26:token=0;
27:token=11;
28:token=6;
29:token=0;
30:token=3;
31:token=9;
32:token=14;
33:token=2;
34:token=1;
35:token=2;
36:token=2;
37:token=11;
38:token=0;
39:token=3;
40:token=1;
41:token=14;
42:token=10;
43:token=10;
44:token=1;
45:token=6;
46:token=6;
47:token=7;
48:token=14;
49:token=14;
50:token=15;
51:token=3;
52:token=14;
53:token=9;
54:token=13;
55:token=15;
56:token=13;
57:token=10;
58:token=9;
59:token=14;
60:token=6;
61:token=0;
62:token=10;
63:token=15;
64:token=9;
65:token=14;
66:token=11;
67:token=3;
68:token=14;
69:token=10;
70:token=10;
71:token=10;
72:token=14;
73:token=10;
74:token=10;
75:token=2;
76:token=2;
77:token=10;
78:token=1;
79:token=14;
80:token=6;
81:token=11;
82:token=2;
83:token=3;
84:token=10;
85:token=11;
86:token=3;
87:token=11;
88:token=11;
89:token=11;
90:token=10;
91:token=10;
92:token=6;
93:token=10;
94:token=9;
95:token=2;
96:token=1;
97:token=3;
98:token=10;
99:token=0;
100:token=9;
101:token=10;
102:token=10;
103:token=6;
104:token=2;
105:token=9;
106:token=7;
107:token=11;
108:token=9;
109:token=3;
110:token=14;
111:token=1;
112:token=2;
113:token=11;
114:token=5;
115:token=7;
116:token=6;
117:token=6;
118:token=3;
119:token=1;
120:token=15;
121:token=2;
122:token=11;
123:token=2;
124:token=6;
125:token=3;
126:token=11;
127:token=1;
default:token=0;endcase
case({|layer,row,index})
132:token=11;
138:token=2;
142:token=6;
257:token=1;
258:token=6;
259:token=10;
260:token=10;
261:token=3;
262:token=3;
263:token=10;
265:token=9;
267:token=1;
269:token=3;
270:token=1;
271:token=4;
272:token=5;
274:token=13;
276:token=11;
281:token=6;
283:token=2;
285:token=15;
301:token=7;
303:token=6;
304:token=3;
308:token=5;
312:token=9;
324:token=13;
429:token=7;
482:token=7;
516:token=6;
529:token=2;
542:token=7;
546:token=7;
558:token=2;
580:token=15;
592:token=1;
624:token=0;
644:token=15;
772:token=7;
782:token=6;
820:token=4;
836:token=10;
840:token=10;
846:token=14;
847:token=4;
848:token=14;
849:token=5;
850:token=1;
851:token=9;
852:token=11;
854:token=10;
860:token=7;
861:token=7;
862:token=10;
865:token=3;
866:token=15;
872:token=11;
874:token=10;
877:token=11;
878:token=1;
879:token=11;
888:token=1;
895:token=6;
896:token=4;
900:token=11;
901:token=5;
904:token=6;
912:token=2;
913:token=1;
914:token=3;
919:token=9;
922:token=3;
924:token=1;
926:token=11;
927:token=12;
928:token=7;
929:token=10;
930:token=15;
931:token=13;
933:token=10;
934:token=15;
935:token=14;
936:token=1;
938:token=14;
939:token=6;
940:token=3;
941:token=1;
942:token=0;
943:token=6;
944:token=2;
945:token=0;
946:token=6;
948:token=2;
949:token=1;
955:token=5;
957:token=14;
958:token=2;
964:token=5;
965:token=0;
966:token=6;
970:token=6;
975:token=10;
986:token=2;
1035:token=11;
1091:token=10;
1094:token=10;
1095:token=3;
1096:token=10;
1098:token=11;
1099:token=0;
1103:token=4;
1106:token=10;
1113:token=13;
1114:token=13;
1115:token=13;
1117:token=7;
1134:token=2;
1162:token=3;
1169:token=2;
1175:token=4;
1182:token=1;
1184:token=14;
1185:token=11;
1186:token=11;
1192:token=1;
1194:token=7;
1200:token=11;
1202:token=9;
1220:token=11;
1250:token=7;
2114:token=7;
2115:token=3;
2116:token=3;
2123:token=11;
2125:token=2;
2126:token=11;
2131:token=14;
2134:token=6;
2184:token=9;
2187:token=3;
2188:token=0;
2190:token=10;
2191:token=3;
2194:token=1;
2249:token=0;
2251:token=1;
2307:token=0;
2308:token=14;
2312:token=0;
2313:token=14;
2314:token=7;
2315:token=1;
2318:token=2;
2321:token=6;
2382:token=2;
2383:token=15;
2563:token=3;
2564:token=7;
2568:token=2;
2569:token=11;
2571:token=0;
2572:token=9;
2573:token=7;
2574:token=10;
2575:token=6;
2578:token=0;
2698:token=10;
2756:token=4;
2760:token=0;
2761:token=7;
2762:token=2;
2766:token=10;
2767:token=10;
2818:token=11;
2819:token=0;
2821:token=6;
2823:token=3;
2824:token=0;
2826:token=9;
2827:token=3;
2828:token=11;
2829:token=15;
2830:token=2;
2832:token=2;
2833:token=3;
2834:token=9;
2835:token=9;
2838:token=11;
2884:token=15;
2888:token=10;
2890:token=2;
2891:token=10;
2892:token=10;
2895:token=15;
2947:token=2;
2958:token=1;
2966:token=11;
3016:token=0;
3017:token=9;
3019:token=6;
3020:token=10;
3022:token=0;
3023:token=9;
3025:token=7;
3080:token=9;
3081:token=11;
3086:token=9;
3087:token=11;
3144:token=1;
3145:token=10;
3148:token=0;
3149:token=7;
3150:token=1;
3340:token=14;
3350:token=6;
3393:token=13;
3394:token=6;
3395:token=11;
3396:token=15;
3397:token=3;
3398:token=11;
3400:token=6;
3401:token=9;
3402:token=11;
3404:token=13;
3405:token=10;
3408:token=10;
3409:token=2;
default:begin end endcase end
endmodule
module net(input [7:0] slot,input signed [8:0] addend,output signed [20:0] curval,input signed [23:0] prior,input [2:0] correction,input clk,rst,go,input signed [15:0] feature,output reg [5:0] index,
 output reg ready,output signed [23:0] value);
 localparam A=21, W=12, W1=12, W2=12;
 reg [1:0] layer;
 reg [4:0] unitid,outid;
 reg signed [W-1:0] tmp;
 reg signed [A-1:0] acc,subtotal,finalsum;
 wire [3:0] token;
 wire busy; reg [2:0] bitpos; mask mem(.*);
 reg [6:0] mag;
 reg invert;
 always @* begin case(token[2:0])
 0:begin mag=0;invert=1;end
1:begin mag=2;invert=1;end
3:begin mag=5;invert=1;end
2:begin mag=10;invert=0;end
6:begin mag=18;invert=0;end
7:begin mag=30;invert=0;end
5:begin mag=50;invert=0;end
4:begin mag=86;invert=0;end
endcase end
 wire minus=token[3]^invert;
 wire signed [15:0] scaled=($signed(feature)+16)>>>5;
 wire signed [9:0] inp=scaled>511?511:scaled< -512?-512:scaled;
 wire signed [W-1:0] src=layer==0?$signed(inp):$signed(tmp);
 wire signed [A-1:0] base=layer==0?acc:layer==1?subtotal:finalsum;

 wire signed [A-1:0] prod=mag[bitpos]?($signed(src)<<<bitpos):0;
 wire signed [A-1:0] total=(slot!=240?(slot[3:0]==0?0:($signed(acc)<<<1)):(ready?finalsum:bitpos==0?base:acc))+(slot!=240?$signed(addend):(ready?$signed(prior):(minus?-prod:prod)));
 assign curval=total;
 always @(posedge clk) if(go||bitpos==6)bitpos<=0;else if(!busy)bitpos<=bitpos+1;
 wire neg=total<0;
 wire [A-1:0] x=neg?~total:total;
 wire signed [7:0] delta=neg?((x+1<16)?113:(x+1<88)?86:(x+1<369)?60:(x+1<512)?16:0):((x<32)?112:(x<73)?103:(x<124)?84:(x<169)?71:(x<209)?63:(x<248)?56:(x<287)?49:(x<323)?45:(x<358)?42:(x<393)?39:(x<427)?37:(x<462)?34:(x<497)?31:(x<512)?29:0);
 wire signed [A-1:0] activated=((neg?$signed(total)>>>4:$signed(total))+delta+16)>>>5;
 
 wire signed [A-1:0] hi=layer==0?(1<<(W1-1))-1:(1<<(W2-1))-1;
 wire signed [W-1:0] neuron=activated>hi?hi:activated< ~hi?~hi:activated;
 assign value=total;
 always @(posedge clk)begin
 ready<=0;
 if(rst)layer<=3;else if(slot!=240)acc<=total;
 else if(go)begin
 layer<=0;index<=0;unitid<=0;outid<=0;acc<=0;subtotal<=0;finalsum<=-(correction*128);
 end else if(busy)begin end else if(bitpos!=6)acc<=total;else case(layer)
 0:begin
 if(index==63)begin
 tmp<=neuron;index<=unitid;layer<=1;acc<=0;
 end else begin index<=index+1;acc<=total;end
 end
 1:begin
 acc<=0;
 if(unitid==22)begin
 tmp<=neuron;layer<=2;index<=outid;unitid<=0;subtotal<=0;
 end else begin subtotal<=total;unitid<=unitid+1;index<=0;layer<=0;end
 end
 2:begin
 acc<=0;finalsum<=total;
 if(outid==20)begin
 ready<=1;layer<=3;
 end else begin outid<=outid+1;index<=0;layer<=0;end
 end
 default:layer<=3;
 endcase
 end
endmodule
module control(input clk,rst,start,input [14:0] m,input [1:0] rolls,
 input ready,input signed [23:0] value,input signed [23:0] prior,input [13:0] rankkey,
 output reg [5:0] action,choice,output reg signed [20:0] winner,output reg done,
 output reg [7:0] slot,output go);
 reg [1:0] state;
 reg [13:0] tiekey;
 wire signed [20:0] score=value;
 assign go=state==1&&slot==240;
 always @(posedge clk)begin
 done<=0;
 if(rst)state<=0;
 else case(state)
 0:if(start)begin
 action<=rolls==0?32:0;state<=1;slot<=0;winner<=-1000000;tiekey<=0;
 end
 1:if(action[5]&&!m[action[3:0]])state<=3;
   else if(slot==240)state<=2;
   else slot<=slot[3:0]==9?slot+7:slot+1;
 2:if(ready)begin
 if(score>winner||(score==winner&&rankkey<tiekey))begin
 choice<=action;winner<=score;tiekey<=rankkey;
 end
 state<=3;end
 3:begin
 slot<=0;
 if(action==46)begin done<=1;state<=0;end
 else begin state<=1;action<=action==30?32:action+1;end
 end
 endcase
 end
endmodule

module chip(input clk,rst,start,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,
 output [5:0] choice,output signed [23:0] winner,output done);
 wire [5:0] action,index;
 wire signed [23:0] prior;
 wire signed [15:0] feature;
 wire [13:0] rankkey;
 wire [7:0] slot;
 wire signed [23:0] value;
 wire signed [8:0] addend;wire signed [20:0] curval;wire go,ready;wire [2:0] correction;
 encoder enc(.*);
 net nn(.*);
 wire signed [20:0] result21;assign winner=result21;control ctl(.winner(result21),.*);
endmodule





