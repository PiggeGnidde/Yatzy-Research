module encoder(input clk,input [2:0] phase,input [14:0] dice,m,input [6:0] upper,input [1:0] rolls,input [5:0] action,input [5:0] index,
output reg signed [15:0] feature,output reg signed [23:0] prior,output reg [21:0] rankkey);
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
3:root=286;
4:root=384;
5:root=405;
6:root=462;
7:root=479;
8:root=512;
9:root=528;
10:root=572;
11:root=587;
12:root=640;
13:root=653;
14:root=689;
15:root=701;
16:root=640;
17:root=653;
18:root=689;
19:root=701;
20:root=746;
21:root=757;
22:root=789;
23:root=799;
24:root=820;
25:root=830;
26:root=859;
27:root=868;
28:root=905;
29:root=914;
30:root=941;
31:root=949;
32:root=768;
33:root=779;
34:root=810;
35:root=820;
36:root=859;
37:root=868;
38:root=896;
39:root=905;
40:root=923;
41:root=932;
42:root=958;
43:root=966;
44:root=1000;
45:root=1008;
46:root=1032;
47:root=1040;
48:root=1000;
49:root=1008;
50:root=1032;
51:root=1040;
52:root=1071;
53:root=1079;
54:root=1101;
55:root=1109;
56:root=1123;
57:root=1130;
58:root=1152;
59:root=1159;
60:root=1187;
61:root=1194;
62:root=1214;
63:root=1221;
default:root=0; endcase end endfunction
function automatic signed [15:0] divn(input integer a); begin case(a)
0:divn=0;
1:divn=1024;
2:divn=512;
3:divn=341;
4:divn=256;
5:divn=205;
6:divn=171;
7:divn=146;
8:divn=128;
9:divn=114;
10:divn=102;
11:divn=93;
12:divn=85;
13:divn=79;
14:divn=73;
15:divn=68;
default:divn=0; endcase end endfunction
function automatic signed [15:0] tenth(input integer a); begin case(a)
0:tenth=0;
1:tenth=102;
2:tenth=205;
3:tenth=307;
4:tenth=410;
5:tenth=512;
6:tenth=614;
7:tenth=717;
8:tenth=819;
9:tenth=922;
10:tenth=1024;
11:tenth=1126;
12:tenth=1229;
13:tenth=1331;
14:tenth=1434;
15:tenth=1536;
16:tenth=1638;
17:tenth=1741;
18:tenth=1843;
19:tenth=1946;
20:tenth=2048;
21:tenth=2150;
22:tenth=2253;
23:tenth=2355;
24:tenth=2458;
25:tenth=2560;
26:tenth=2662;
27:tenth=2765;
28:tenth=2867;
29:tenth=2970;
30:tenth=3072;
default:tenth=0; endcase end endfunction
function automatic signed [15:0] fifth(input integer a); begin case(a)
0:fifth=0;
1:fifth=205;
2:fifth=410;
3:fifth=614;
4:fifth=819;
5:fifth=1024;
6:fifth=1229;
7:fifth=1434;
8:fifth=1638;
9:fifth=1843;
10:fifth=2048;
11:fifth=2253;
12:fifth=2458;
13:fifth=2662;
14:fifth=2867;
15:fifth=3072;
16:fifth=3277;
17:fifth=3482;
18:fifth=3686;
19:fifth=3891;
20:fifth=4096;
21:fifth=4301;
22:fifth=4506;
23:fifth=4710;
24:fifth=4915;
default:fifth=0; endcase end endfunction
function automatic signed [15:0] over36(input integer a); begin case(a)
0:over36=0;
1:over36=28;
2:over36=57;
3:over36=85;
4:over36=114;
5:over36=142;
6:over36=171;
7:over36=199;
8:over36=228;
9:over36=256;
10:over36=284;
11:over36=313;
12:over36=341;
13:over36=370;
14:over36=398;
15:over36=427;
16:over36=455;
17:over36=484;
18:over36=512;
19:over36=540;
20:over36=569;
21:over36=597;
22:over36=626;
23:over36=654;
24:over36=683;
25:over36=711;
26:over36=740;
27:over36=768;
28:over36=796;
29:over36=825;
30:over36=853;
31:over36=882;
32:over36=910;
33:over36=939;
34:over36=967;
35:over36=996;
36:over36=1024;
37:over36=1052;
38:over36=1081;
39:over36=1109;
40:over36=1138;
41:over36=1166;
42:over36=1195;
43:over36=1223;
44:over36=1252;
45:over36=1280;
46:over36=1308;
47:over36=1337;
48:over36=1365;
49:over36=1394;
50:over36=1422;
51:over36=1451;
52:over36=1479;
53:over36=1508;
54:over36=1536;
55:over36=1564;
56:over36=1593;
57:over36=1621;
58:over36=1650;
59:over36=1678;
60:over36=1707;
61:over36=1735;
62:over36=1764;
63:over36=1792;
64:over36=1820;
65:over36=1849;
66:over36=1877;
67:over36=1906;
68:over36=1934;
69:over36=1963;
70:over36=1991;
71:over36=2020;
72:over36=2048;
73:over36=2076;
74:over36=2105;
75:over36=2133;
76:over36=2162;
77:over36=2190;
78:over36=2219;
79:over36=2247;
80:over36=2276;
81:over36=2304;
82:over36=2332;
83:over36=2361;
84:over36=2389;
85:over36=2418;
86:over36=2446;
87:over36=2475;
88:over36=2503;
89:over36=2532;
90:over36=2560;
91:over36=2588;
92:over36=2617;
93:over36=2645;
94:over36=2674;
95:over36=2702;
96:over36=2731;
97:over36=2759;
98:over36=2788;
99:over36=2816;
100:over36=2844;
101:over36=2873;
102:over36=2901;
103:over36=2930;
104:over36=2958;
105:over36=2987;
106:over36=3015;
107:over36=3044;
108:over36=3072;
109:over36=3100;
110:over36=3129;
111:over36=3157;
112:over36=3186;
113:over36=3214;
114:over36=3243;
115:over36=3271;
116:over36=3300;
117:over36=3328;
118:over36=3356;
119:over36=3385;
120:over36=3413;
121:over36=3442;
122:over36=3470;
123:over36=3499;
124:over36=3527;
125:over36=3556;
126:over36=3584;
127:over36=3612;
128:over36=3641;
129:over36=3669;
130:over36=3698;
131:over36=3726;
132:over36=3755;
133:over36=3783;
134:over36=3812;
135:over36=3840;
136:over36=3868;
137:over36=3897;
138:over36=3925;
139:over36=3954;
140:over36=3982;
141:over36=4011;
142:over36=4039;
143:over36=4068;
144:over36=4096;
default:over36=0; endcase end endfunction

function automatic signed [15:0] norm(input signed [8:0] arg,input signed [14:0] scale);
 integer a; begin a=(arg*scale+4)>>>3;norm=a>2048?2048:a< -2048?-2048:a;end
endfunction
reg signed [15:0] sa,sb,ta,tb;
 integer pick,deltaA,deltaB,inv;
 always @(posedge clk) if(phase<6)begin
 sa <= (phase==0?0:sa)+deltaA;
 sb <= (phase==0?0:sb)+deltaB;
 if(phase==0||pick==f)begin ta<=pick==f?deltaA:0;tb<=pick==f?deltaB:0;end
 end
 reg signed [3:0] u[0:6]; reg signed [15:0] x[0:63],a[0:6],b[0:6],scale[0:6];
reg signed [3:0] n,k,l,f,g,y,p,q,tr,quad;reg signed [6:0] s,hits,tot,ww,r,rows;integer i,j,mult,twos,delta,ff,mar,h,c,sc,base,sm,lc,live,hit,dead;
reg wr,first,solo,mono,openface;
function automatic signed [7:0] bonus(input signed [7:0] t,need);
 integer v;begin
 v=25+3*(3*t-need);
 bonus=need<=0?50:need>5*t?0:v<0?0:v>50?50:v;
 end endfunction
 wire top=wr&&c<6;
 wire [2:0] face=wr?(top?ff:0):f;
 wire [2:0] count=wr?(top?u[ff]:0):k;
 wire [2:0] second=wr?0:l;
 wire [2:0] total=wr?count:n;
 wire [15:0] extra={top,3*ww>=r,r>0&&r<=count*face,r>0&&r<=5*ww,
 count+second==total,total>=3,count<=1,count==total,face!=0&&m[face-1],
 second>=2,count>=4,count>=3,count>=2,face};
 wire [47:0] low={wr&&c<6?u[ff][2:0]:3'd0,wr,wr?action[3:0]:4'd0,!wr&&first,wr?18'd0:{u[6][2:0],u[5][2:0],u[4][2:0],u[3][2:0],u[2][2:0],u[1][2:0]},r[5:0],m};
reg [109:0] rbits;
wire [63:0] raw={extra,low};
wire [109:0] statebits=phase==0?0:rbits;
wire [15:0] truth0=16'haeb8;
wire [3:0] ix0={statebits[1],raw[28],raw[51],raw[50]};
always @(posedge clk) if(phase<4) rbits[0]<=truth0[ix0];
wire [15:0] truth1=16'h681c;
wire [3:0] ix1={statebits[0],raw[26],raw[42],raw[53]};
always @(posedge clk) if(phase<4) rbits[1]<=truth1[ix1];
wire [15:0] truth2=16'hdc77;
wire [3:0] ix2={statebits[3],raw[26],raw[56],statebits[1]};
always @(posedge clk) if(phase<4) rbits[2]<=truth2[ix2];
wire [15:0] truth3=16'h537d;
wire [3:0] ix3={statebits[2],raw[54],raw[52],statebits[1]};
always @(posedge clk) if(phase<4) rbits[3]<=truth3[ix3];
wire [15:0] truth4=16'hb86e;
wire [3:0] ix4={statebits[5],raw[23],raw[63],statebits[3]};
always @(posedge clk) if(phase<4) rbits[4]<=truth4[ix4];
wire [15:0] truth5=16'hb8aa;
wire [3:0] ix5={statebits[4],statebits[1],statebits[3],raw[47]};
always @(posedge clk) if(phase<4) rbits[5]<=truth5[ix5];
wire [15:0] truth6=16'h76be;
wire [3:0] ix6={statebits[7],statebits[4],raw[40],statebits[5]};
always @(posedge clk) if(phase<4) rbits[6]<=truth6[ix6];
wire [15:0] truth7=16'h6270;
wire [3:0] ix7={statebits[6],statebits[4],statebits[1],raw[50]};
always @(posedge clk) if(phase<4) rbits[7]<=truth7[ix7];
wire [15:0] truth8=16'h1bad;
wire [3:0] ix8={statebits[9],raw[41],raw[53],statebits[1]};
always @(posedge clk) if(phase<4) rbits[8]<=truth8[ix8];
wire [15:0] truth9=16'ha637;
wire [3:0] ix9={statebits[8],raw[29],raw[55],statebits[7]};
always @(posedge clk) if(phase<4) rbits[9]<=truth9[ix9];
wire [15:0] truth10=16'hf027;
wire [3:0] ix10={statebits[11],raw[26],statebits[8],raw[56]};
always @(posedge clk) if(phase<4) rbits[10]<=truth10[ix10];
wire [15:0] truth11=16'he5f8;
wire [3:0] ix11={statebits[10],raw[40],raw[56],raw[45]};
always @(posedge clk) if(phase<4) rbits[11]<=truth11[ix11];
wire [15:0] truth12=16'haf09;
wire [3:0] ix12={statebits[13],statebits[8],raw[34],statebits[7]};
always @(posedge clk) if(phase<4) rbits[12]<=truth12[ix12];
wire [15:0] truth13=16'ha2a3;
wire [3:0] ix13={statebits[12],raw[50],raw[61],statebits[5]};
always @(posedge clk) if(phase<4) rbits[13]<=truth13[ix13];
wire [15:0] truth14=16'hb6ca;
wire [3:0] ix14={statebits[15],raw[63],raw[61],statebits[5]};
always @(posedge clk) if(phase<4) rbits[14]<=truth14[ix14];
wire [15:0] truth15=16'h462f;
wire [3:0] ix15={statebits[14],statebits[10],raw[29],raw[19]};
always @(posedge clk) if(phase<4) rbits[15]<=truth15[ix15];
wire [15:0] truth16=16'h67b9;
wire [3:0] ix16={statebits[17],raw[58],raw[51],statebits[9]};
always @(posedge clk) if(phase<4) rbits[16]<=truth16[ix16];
wire [15:0] truth17=16'h83b0;
wire [3:0] ix17={statebits[16],statebits[4],raw[47],statebits[8]};
always @(posedge clk) if(phase<4) rbits[17]<=truth17[ix17];
wire [15:0] truth18=16'h7dbb;
wire [3:0] ix18={statebits[19],raw[52],statebits[17],raw[59]};
always @(posedge clk) if(phase<4) rbits[18]<=truth18[ix18];
wire [15:0] truth19=16'hd29f;
wire [3:0] ix19={statebits[18],raw[49],raw[27],statebits[5]};
always @(posedge clk) if(phase<4) rbits[19]<=truth19[ix19];
wire [15:0] truth20=16'h1e99;
wire [3:0] ix20={statebits[21],raw[40],statebits[6],raw[21]};
always @(posedge clk) if(phase<4) rbits[20]<=truth20[ix20];
wire [15:0] truth21=16'h18a0;
wire [3:0] ix21={statebits[20],statebits[7],raw[42],raw[33]};
always @(posedge clk) if(phase<4) rbits[21]<=truth21[ix21];
wire [15:0] truth22=16'hcb64;
wire [3:0] ix22={statebits[23],raw[37],statebits[5],raw[8]};
always @(posedge clk) if(phase<4) rbits[22]<=truth22[ix22];
wire [15:0] truth23=16'h23cb;
wire [3:0] ix23={statebits[22],raw[53],statebits[3],statebits[4]};
always @(posedge clk) if(phase<4) rbits[23]<=truth23[ix23];
wire [15:0] truth24=16'h312b;
wire [3:0] ix24={statebits[25],statebits[21],raw[60],statebits[23]};
always @(posedge clk) if(phase<4) rbits[24]<=truth24[ix24];
wire [15:0] truth25=16'h03c5;
wire [3:0] ix25={statebits[24],statebits[14],raw[31],statebits[4]};
always @(posedge clk) if(phase<4) rbits[25]<=truth25[ix25];
wire [15:0] truth26=16'h3d1e;
wire [3:0] ix26={statebits[27],raw[22],statebits[12],raw[42]};
always @(posedge clk) if(phase<4) rbits[26]<=truth26[ix26];
wire [15:0] truth27=16'h93d6;
wire [3:0] ix27={statebits[26],raw[26],raw[54],statebits[17]};
always @(posedge clk) if(phase<4) rbits[27]<=truth27[ix27];
wire [15:0] truth28=16'h95ef;
wire [3:0] ix28={statebits[29],raw[45],raw[29],statebits[15]};
always @(posedge clk) if(phase<4) rbits[28]<=truth28[ix28];
wire [15:0] truth29=16'hab99;
wire [3:0] ix29={statebits[28],raw[2],statebits[20],raw[44]};
always @(posedge clk) if(phase<4) rbits[29]<=truth29[ix29];
wire [15:0] truth30=16'h3473;
wire [3:0] ix30={statebits[31],raw[51],raw[36],raw[47]};
always @(posedge clk) if(phase<4) rbits[30]<=truth30[ix30];
wire [15:0] truth31=16'hab83;
wire [3:0] ix31={statebits[30],statebits[20],statebits[12],statebits[18]};
always @(posedge clk) if(phase<4) rbits[31]<=truth31[ix31];
wire [15:0] truth32=16'h2fc0;
wire [3:0] ix32={statebits[33],statebits[1],raw[34],statebits[19]};
always @(posedge clk) if(phase<4) rbits[32]<=truth32[ix32];
wire [15:0] truth33=16'ha5b8;
wire [3:0] ix33={statebits[32],statebits[20],raw[63],statebits[26]};
always @(posedge clk) if(phase<4) rbits[33]<=truth33[ix33];
wire [15:0] truth34=16'h7ce6;
wire [3:0] ix34={statebits[35],raw[62],raw[43],statebits[13]};
always @(posedge clk) if(phase<4) rbits[34]<=truth34[ix34];
wire [15:0] truth35=16'h2c8c;
wire [3:0] ix35={statebits[34],raw[8],raw[27],statebits[33]};
always @(posedge clk) if(phase<4) rbits[35]<=truth35[ix35];
wire [15:0] truth36=16'h4e9e;
wire [3:0] ix36={statebits[37],raw[50],raw[44],statebits[26]};
always @(posedge clk) if(phase<4) rbits[36]<=truth36[ix36];
wire [15:0] truth37=16'h83e7;
wire [3:0] ix37={statebits[36],raw[32],raw[40],raw[59]};
always @(posedge clk) if(phase<4) rbits[37]<=truth37[ix37];
wire [15:0] truth38=16'h58f6;
wire [3:0] ix38={statebits[39],raw[53],statebits[34],statebits[14]};
always @(posedge clk) if(phase<4) rbits[38]<=truth38[ix38];
wire [15:0] truth39=16'h003d;
wire [3:0] ix39={statebits[38],statebits[24],statebits[12],statebits[27]};
always @(posedge clk) if(phase<4) rbits[39]<=truth39[ix39];
wire [15:0] truth40=16'hc93d;
wire [3:0] ix40={statebits[41],raw[55],statebits[24],raw[47]};
always @(posedge clk) if(phase<4) rbits[40]<=truth40[ix40];
wire [15:0] truth41=16'hc80e;
wire [3:0] ix41={statebits[40],raw[47],raw[52],statebits[33]};
always @(posedge clk) if(phase<4) rbits[41]<=truth41[ix41];
wire [15:0] truth42=16'h64d6;
wire [3:0] ix42={statebits[43],raw[28],raw[53],raw[41]};
always @(posedge clk) if(phase<4) rbits[42]<=truth42[ix42];
wire [15:0] truth43=16'h25ce;
wire [3:0] ix43={statebits[42],raw[29],statebits[41],raw[49]};
always @(posedge clk) if(phase<4) rbits[43]<=truth43[ix43];
wire [15:0] truth44=16'h2318;
wire [3:0] ix44={statebits[45],statebits[37],statebits[21],statebits[37]};
always @(posedge clk) if(phase<4) rbits[44]<=truth44[ix44];
wire [15:0] truth45=16'h0113;
wire [3:0] ix45={statebits[44],statebits[25],raw[20],statebits[36]};
always @(posedge clk) if(phase<4) rbits[45]<=truth45[ix45];
wire [15:0] truth46=16'h251a;
wire [3:0] ix46={statebits[47],statebits[6],raw[13],raw[41]};
always @(posedge clk) if(phase<4) rbits[46]<=truth46[ix46];
wire [15:0] truth47=16'h46d9;
wire [3:0] ix47={statebits[46],raw[57],raw[42],raw[20]};
always @(posedge clk) if(phase<4) rbits[47]<=truth47[ix47];
wire [15:0] truth48=16'hff29;
wire [3:0] ix48={statebits[49],statebits[5],statebits[44],statebits[38]};
always @(posedge clk) if(phase<4) rbits[48]<=truth48[ix48];
wire [15:0] truth49=16'hf4f9;
wire [3:0] ix49={statebits[48],statebits[7],raw[57],statebits[26]};
always @(posedge clk) if(phase<4) rbits[49]<=truth49[ix49];
wire [15:0] truth50=16'h7f2e;
wire [3:0] ix50={statebits[51],statebits[9],statebits[0],statebits[2]};
always @(posedge clk) if(phase<4) rbits[50]<=truth50[ix50];
wire [15:0] truth51=16'h5763;
wire [3:0] ix51={statebits[50],raw[57],raw[37],statebits[31]};
always @(posedge clk) if(phase<4) rbits[51]<=truth51[ix51];
wire [15:0] truth52=16'hb014;
wire [3:0] ix52={statebits[53],statebits[14],statebits[38],statebits[42]};
always @(posedge clk) if(phase<4) rbits[52]<=truth52[ix52];
wire [15:0] truth53=16'h14b5;
wire [3:0] ix53={statebits[52],raw[61],raw[44],raw[62]};
always @(posedge clk) if(phase<4) rbits[53]<=truth53[ix53];
wire [15:0] truth54=16'hd002;
wire [3:0] ix54={statebits[55],statebits[6],raw[9],statebits[1]};
always @(posedge clk) if(phase<4) rbits[54]<=truth54[ix54];
wire [15:0] truth55=16'h9327;
wire [3:0] ix55={statebits[54],statebits[38],raw[46],raw[41]};
always @(posedge clk) if(phase<4) rbits[55]<=truth55[ix55];
wire [15:0] truth56=16'h414b;
wire [3:0] ix56={statebits[57],statebits[45],statebits[45],raw[39]};
always @(posedge clk) if(phase<4) rbits[56]<=truth56[ix56];
wire [15:0] truth57=16'ha33b;
wire [3:0] ix57={statebits[56],raw[58],raw[54],raw[49]};
always @(posedge clk) if(phase<4) rbits[57]<=truth57[ix57];
wire [15:0] truth58=16'h22c3;
wire [3:0] ix58={statebits[59],statebits[9],raw[6],raw[57]};
always @(posedge clk) if(phase<4) rbits[58]<=truth58[ix58];
wire [15:0] truth59=16'ha460;
wire [3:0] ix59={statebits[58],raw[9],raw[14],statebits[4]};
always @(posedge clk) if(phase<4) rbits[59]<=truth59[ix59];
wire [15:0] truth60=16'h7f72;
wire [3:0] ix60={statebits[61],raw[34],statebits[41],statebits[47]};
always @(posedge clk) if(phase<4) rbits[60]<=truth60[ix60];
wire [15:0] truth61=16'h8081;
wire [3:0] ix61={statebits[60],raw[33],statebits[48],raw[47]};
always @(posedge clk) if(phase<4) rbits[61]<=truth61[ix61];
wire [15:0] truth62=16'hd633;
wire [3:0] ix62={statebits[63],statebits[9],raw[49],raw[47]};
always @(posedge clk) if(phase<4) rbits[62]<=truth62[ix62];
wire [15:0] truth63=16'heef6;
wire [3:0] ix63={statebits[62],raw[36],raw[20],statebits[45]};
always @(posedge clk) if(phase<4) rbits[63]<=truth63[ix63];
wire [15:0] truth64=16'h3952;
wire [3:0] ix64={statebits[65],statebits[22],raw[53],raw[24]};
always @(posedge clk) if(phase<4) rbits[64]<=truth64[ix64];
wire [15:0] truth65=16'he7b6;
wire [3:0] ix65={statebits[64],raw[30],statebits[50],raw[34]};
always @(posedge clk) if(phase<4) rbits[65]<=truth65[ix65];
wire [15:0] truth66=16'hfbb4;
wire [3:0] ix66={statebits[67],raw[55],raw[38],raw[43]};
always @(posedge clk) if(phase<4) rbits[66]<=truth66[ix66];
wire [15:0] truth67=16'hcf60;
wire [3:0] ix67={statebits[66],statebits[12],statebits[54],raw[13]};
always @(posedge clk) if(phase<4) rbits[67]<=truth67[ix67];
wire [15:0] truth68=16'h59dd;
wire [3:0] ix68={statebits[69],raw[12],raw[13],raw[43]};
always @(posedge clk) if(phase<4) rbits[68]<=truth68[ix68];
wire [15:0] truth69=16'h82ec;
wire [3:0] ix69={statebits[68],raw[45],statebits[35],raw[63]};
always @(posedge clk) if(phase<4) rbits[69]<=truth69[ix69];
wire [15:0] truth70=16'h3925;
wire [3:0] ix70={statebits[71],raw[10],raw[4],statebits[23]};
always @(posedge clk) if(phase<4) rbits[70]<=truth70[ix70];
wire [15:0] truth71=16'hf8de;
wire [3:0] ix71={statebits[70],statebits[19],raw[23],statebits[39]};
always @(posedge clk) if(phase<4) rbits[71]<=truth71[ix71];
wire [15:0] truth72=16'hb252;
wire [3:0] ix72={statebits[73],raw[46],raw[62],raw[33]};
always @(posedge clk) if(phase<4) rbits[72]<=truth72[ix72];
wire [15:0] truth73=16'h2111;
wire [3:0] ix73={statebits[72],statebits[6],raw[32],raw[23]};
always @(posedge clk) if(phase<4) rbits[73]<=truth73[ix73];
wire [15:0] truth74=16'h2509;
wire [3:0] ix74={statebits[75],raw[12],statebits[5],raw[29]};
always @(posedge clk) if(phase<4) rbits[74]<=truth74[ix74];
wire [15:0] truth75=16'h3751;
wire [3:0] ix75={statebits[74],raw[25],raw[29],statebits[6]};
always @(posedge clk) if(phase<4) rbits[75]<=truth75[ix75];
wire [15:0] truth76=16'h2463;
wire [3:0] ix76={statebits[77],raw[52],statebits[67],raw[47]};
always @(posedge clk) if(phase<4) rbits[76]<=truth76[ix76];
wire [15:0] truth77=16'h2707;
wire [3:0] ix77={statebits[76],raw[11],raw[22],raw[37]};
always @(posedge clk) if(phase<4) rbits[77]<=truth77[ix77];
wire [15:0] truth78=16'he218;
wire [3:0] ix78={statebits[79],raw[60],statebits[18],raw[11]};
always @(posedge clk) if(phase<4) rbits[78]<=truth78[ix78];
wire [15:0] truth79=16'h86e2;
wire [3:0] ix79={statebits[78],raw[39],raw[35],raw[17]};
always @(posedge clk) if(phase<4) rbits[79]<=truth79[ix79];
wire [15:0] truth80=16'h0391;
wire [3:0] ix80={statebits[81],statebits[16],raw[0],raw[14]};
always @(posedge clk) if(phase<4) rbits[80]<=truth80[ix80];
wire [15:0] truth81=16'h6e78;
wire [3:0] ix81={statebits[80],raw[44],raw[51],raw[0]};
always @(posedge clk) if(phase<4) rbits[81]<=truth81[ix81];
wire [15:0] truth82=16'hb53a;
wire [3:0] ix82={statebits[83],statebits[21],raw[55],statebits[36]};
always @(posedge clk) if(phase<4) rbits[82]<=truth82[ix82];
wire [15:0] truth83=16'hc610;
wire [3:0] ix83={statebits[82],raw[12],raw[13],statebits[66]};
always @(posedge clk) if(phase<4) rbits[83]<=truth83[ix83];
wire [15:0] truth84=16'h3090;
wire [3:0] ix84={statebits[85],raw[63],raw[56],statebits[44]};
always @(posedge clk) if(phase<4) rbits[84]<=truth84[ix84];
wire [15:0] truth85=16'h81d6;
wire [3:0] ix85={statebits[84],raw[46],raw[45],statebits[59]};
always @(posedge clk) if(phase<4) rbits[85]<=truth85[ix85];
wire [15:0] truth86=16'hb8ba;
wire [3:0] ix86={statebits[87],raw[31],raw[8],statebits[47]};
always @(posedge clk) if(phase<4) rbits[86]<=truth86[ix86];
wire [15:0] truth87=16'h1b42;
wire [3:0] ix87={statebits[86],raw[19],statebits[40],raw[60]};
always @(posedge clk) if(phase<4) rbits[87]<=truth87[ix87];
wire [15:0] truth88=16'ha03f;
wire [3:0] ix88={statebits[89],raw[38],statebits[5],statebits[28]};
always @(posedge clk) if(phase<4) rbits[88]<=truth88[ix88];
wire [15:0] truth89=16'h9a9b;
wire [3:0] ix89={statebits[88],raw[10],statebits[55],statebits[59]};
always @(posedge clk) if(phase<4) rbits[89]<=truth89[ix89];
wire [15:0] truth90=16'h232d;
wire [3:0] ix90={statebits[91],raw[6],raw[22],raw[41]};
always @(posedge clk) if(phase<4) rbits[90]<=truth90[ix90];
wire [15:0] truth91=16'h92c1;
wire [3:0] ix91={statebits[90],statebits[68],statebits[61],raw[39]};
always @(posedge clk) if(phase<4) rbits[91]<=truth91[ix91];
wire [15:0] truth92=16'hc6f0;
wire [3:0] ix92={statebits[93],raw[56],raw[54],raw[45]};
always @(posedge clk) if(phase<4) rbits[92]<=truth92[ix92];
wire [15:0] truth93=16'h8d27;
wire [3:0] ix93={statebits[92],raw[44],raw[41],raw[26]};
always @(posedge clk) if(phase<4) rbits[93]<=truth93[ix93];
wire [15:0] truth94=16'h950d;
wire [3:0] ix94={statebits[95],raw[59],statebits[29],raw[54]};
always @(posedge clk) if(phase<4) rbits[94]<=truth94[ix94];
wire [15:0] truth95=16'had54;
wire [3:0] ix95={statebits[94],raw[55],statebits[92],raw[36]};
always @(posedge clk) if(phase<4) rbits[95]<=truth95[ix95];
wire [15:0] truth96=16'h89e3;
wire [3:0] ix96={statebits[97],raw[39],statebits[4],statebits[19]};
always @(posedge clk) if(phase<4) rbits[96]<=truth96[ix96];
wire [15:0] truth97=16'h6dce;
wire [3:0] ix97={statebits[96],raw[43],raw[34],raw[59]};
always @(posedge clk) if(phase<4) rbits[97]<=truth97[ix97];
wire [15:0] truth98=16'ha1cc;
wire [3:0] ix98={statebits[99],raw[58],raw[26],statebits[56]};
always @(posedge clk) if(phase<4) rbits[98]<=truth98[ix98];
wire [15:0] truth99=16'hb80f;
wire [3:0] ix99={statebits[98],raw[51],raw[27],raw[24]};
always @(posedge clk) if(phase<4) rbits[99]<=truth99[ix99];
wire [15:0] truth100=16'h922c;
wire [3:0] ix100={statebits[101],statebits[11],statebits[77],statebits[36]};
always @(posedge clk) if(phase<4) rbits[100]<=truth100[ix100];
wire [15:0] truth101=16'h7849;
wire [3:0] ix101={statebits[100],statebits[77],statebits[40],raw[59]};
always @(posedge clk) if(phase<4) rbits[101]<=truth101[ix101];
wire [15:0] truth102=16'h6ff0;
wire [3:0] ix102={statebits[103],raw[34],statebits[80],raw[48]};
always @(posedge clk) if(phase<4) rbits[102]<=truth102[ix102];
wire [15:0] truth103=16'hc372;
wire [3:0] ix103={statebits[102],raw[10],raw[38],raw[7]};
always @(posedge clk) if(phase<4) rbits[103]<=truth103[ix103];
wire [15:0] truth104=16'h8425;
wire [3:0] ix104={statebits[105],raw[57],raw[36],raw[25]};
always @(posedge clk) if(phase<4) rbits[104]<=truth104[ix104];
wire [15:0] truth105=16'h71d4;
wire [3:0] ix105={statebits[104],raw[55],statebits[83],statebits[89]};
always @(posedge clk) if(phase<4) rbits[105]<=truth105[ix105];
wire [15:0] truth106=16'h713d;
wire [3:0] ix106={statebits[107],statebits[68],statebits[74],raw[38]};
always @(posedge clk) if(phase<4) rbits[106]<=truth106[ix106];
wire [15:0] truth107=16'hbd03;
wire [3:0] ix107={statebits[106],raw[56],raw[7],raw[24]};
always @(posedge clk) if(phase<4) rbits[107]<=truth107[ix107];
wire [15:0] truth108=16'hcc42;
wire [3:0] ix108={statebits[109],raw[20],raw[52],statebits[36]};
always @(posedge clk) if(phase<4) rbits[108]<=truth108[ix108];
wire [15:0] truth109=16'h48ce;
wire [3:0] ix109={statebits[108],raw[40],statebits[15],statebits[40]};
always @(posedge clk) if(phase<4) rbits[109]<=truth109[ix109];
wire signed [23:0] adjust=(rbits[0]?(2048):0) +
(rbits[1]?(-8192):0) +
(rbits[2]?(1024):0) +
(rbits[3]?(-2048):0) +
(rbits[4]?(-2048):0) +
(rbits[5]?(-2048):0) +
(rbits[6]?(-1024):0) +
(rbits[7]?(1024):0) +
(rbits[8]?(-2048):0) +
(rbits[9]?(-1024):0) +
(rbits[10]?(4096):0) +
(rbits[12]?(-2048):0) +
(rbits[13]?(2048):0) +
(rbits[14]?(2048):0) +
(rbits[15]?(4096):0) +
(rbits[16]?(2048):0) +
(rbits[17]?(1024):0) +
(rbits[18]?(-1024):0) +
(rbits[19]?(1024):0) +
(rbits[20]?(-1024):0) +
(rbits[21]?(-512):0) +
(rbits[22]?(-1024):0) +
(rbits[23]?(-1024):0) +
(rbits[24]?(-512):0) +
(rbits[25]?(2048):0) +
(rbits[26]?(-1024):0) +
(rbits[27]?(512):0) +
(rbits[28]?(1024):0) +
(rbits[29]?(256):0) +
(rbits[30]?(-256):0) +
(rbits[31]?(-512):0) +
(rbits[32]?(-512):0) +
(rbits[33]?(1024):0) +
(rbits[34]?(512):0) +
(rbits[35]?(-512):0) +
(rbits[36]?(-512):0) +
(rbits[37]?(-256):0) +
(rbits[38]?(512):0) +
(rbits[39]?(-512):0) +
(rbits[40]?(-512):0) +
(rbits[42]?(1024):0) +
(rbits[43]?(-256):0) +
(rbits[44]?(2048):0) +
(rbits[45]?(256):0) +
(rbits[46]?(-1024):0) +
(rbits[47]?(512):0) +
(rbits[48]?(-512):0) +
(rbits[49]?(256):0) +
(rbits[50]?(-512):0) +
(rbits[52]?(-512):0) +
(rbits[53]?(-4096):0) +
(rbits[54]?(-512):0) +
(rbits[55]?(-128):0) +
(rbits[56]?(-1024):0) +
(rbits[57]?(128):0) +
(rbits[58]?(-512):0) +
(rbits[60]?(512):0) +
(rbits[61]?(1024):0) +
(rbits[62]?(-512):0) +
(rbits[63]?(512):0) +
(rbits[64]?(512):0) +
(rbits[66]?(512):0) +
(rbits[68]?(-256):0) +
(rbits[69]?(-512):0) +
(rbits[71]?(256):0) +
(rbits[72]?(1024):0) +
(rbits[73]?(2048):0) +
(rbits[74]?(-256):0) +
(rbits[75]?(-256):0) +
(rbits[77]?(256):0) +
(rbits[78]?(256):0) +
(rbits[79]?(-256):0) +
(rbits[80]?(-512):0) +
(rbits[82]?(512):0) +
(rbits[84]?(1024):0) +
(rbits[85]?(-512):0) +
(rbits[88]?(512):0) +
(rbits[89]?(512):0) +
(rbits[90]?(256):0) +
(rbits[91]?(-512):0) +
(rbits[92]?(-1024):0) +
(rbits[93]?(512):0) +
(rbits[94]?(-256):0) +
(rbits[95]?(-256):0) +
(rbits[96]?(512):0) +
(rbits[98]?(512):0) +
(rbits[101]?(-512):0) +
(rbits[102]?(-1024):0) +
(rbits[103]?(256):0) +
(rbits[104]?(512):0) +
(rbits[105]?(-256):0) +
(rbits[106]?(-512):0) +
(rbits[108]?(-512):0);
always @* begin
 wr=action[5];first=rolls==2; c=action[3:0];
 r=upper>=63?0:63-upper;
 rows=0; for(i=0;i<15;i=i+1)rows=rows+m[i];
 ww=0; for(i=1;i<=6;i=i+1)if(m[i-1])ww=ww+i;
 mar=6*ww-2*r+1;
 live=(r>0&&r<=5*ww);
 h=r==0?2048:!live?-2048:norm(mar,recip(m[5:0]));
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
    x[59]=x[59]+(y>=2)*1024;x[60]=x[60]+(y*i>=r&&r>0)*1024;
   end
 end
 pick=phase<6?phase+1:1;
 inv=scale[pick];
 deltaA=u[pick]&&m[pick-1]?norm(mar+2*(u[pick]-1)*pick,inv)-h:0;
 deltaB=u[pick]&&m[pick-1]?norm(mar+2*(u[pick]-2)*pick,inv)-h:0;
 x[58]=sa;x[61]=sb;
 rankkey={1'b0,n[2:0],u[6][2:0],u[5][2:0],u[4][2:0],u[3][2:0],u[2][2:0],u[1][2:0]};
 solo=k<=1;mono=n==k&&k>0;openface=f>0&&m[f-1];
 delta=(s-4*n)*256;
 ff=c+1;mult=0;twos=0;sc=0;base=0;hit=0;dead=0;
 if(wr)begin
  rankkey={1'b1,17'd0,action[3:0]};
  for(i=15;i<64;i=i+1)x[i]=0;
  x[15]=1024;
  if(c<6)begin
   y=u[ff];sc=y*ff;
   base=3072*ff;
   hit=sc>=r;dead=r>sc+5*(ww-ff);
   x[16]=1024;x[17]=ff*256;
   x[18]=hit?2048:dead?-2048:norm(mar+2*(y-3)*ff,scale[ff]);
   x[19]=(y-3)*ff*128;x[20]=(scale[ff]+2)>>>2;x[21]=hit*1024;
   x[45]=x[18]-h;x[46]=(y-3)*1024;x[47]=y>3?(y-3)*ff*256:0;
   x[48]=(scale[ff]*ff+8)>>>4;x[49]=(r>0&&hit)*1024;x[50]=dead*1024;
   x[51]=(scale[ff]==8192)*1024;x[52]=live?x[45]:0;x[53]=(r==0)*1024;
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
  x[57]=lc*16;x[62]=over36(sm);x[63]=mono&&openface?ta:0;
 end

 feature=0;
end
always @* prior=sc*1024-base+adjust+(top?1024*(bonus(ww-ff,r-sc)-bonus(ww,r)):0);
endmodule
module control(input clk,rst,start,input [14:0] m,input [1:0] rolls,
 input ready,input signed [23:0] value,input signed [23:0] prior,input [21:0] rankkey,
 output reg [5:0] action,choice,output reg signed [23:0] winner,output reg done,
 output reg [2:0] phase,output go);
 reg [1:0] state;
 reg [21:0] tiekey;
 wire signed [23:0] score=value+prior;
 assign go=state==1&&phase==4;
 always @(posedge clk)begin
 done<=0;
 if(rst)state<=0;
 else case(state)
 0:if(start)begin
 action<=rolls==0?32:0;state<=1;phase<=0;winner<=-8000000;tiekey<=0;
 end
 1:if(action[5]&&!m[action[3:0]])state<=3;
   else if(phase==4)state<=2;
   else phase<=phase+1;
 2:if(ready)begin
 if(score>winner||(score==winner&&rankkey<tiekey))begin
 choice<=action;winner<=score;tiekey<=rankkey;
 end
 state<=3;end
 3:begin
 phase<=0;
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
 wire [21:0] rankkey;
 wire [2:0] phase;
 wire signed [23:0] value;
 wire go,ready;
 encoder enc(.*);
 assign ready=1;assign value=0;assign index=0;
 control ctl(.*);
endmodule

