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
wire [47:0] raw={wr&&c<6?u[ff][2:0]:3'd0,wr,wr?action[3:0]:4'd0,!wr&&first,wr?18'd0:{u[6][2:0],u[5][2:0],u[4][2:0],u[3][2:0],u[2][2:0],u[1][2:0]},r[5:0],m};
wire [63:0] lut0=64'h0000000000000001;
wire [5:0] key0={((!raw[30]&raw[44])&raw[21]),(!(((!raw[13]&raw[38])&raw[12])^raw[44])),(!raw[2]&(!raw[13]&raw[38])),(!raw[26]&(raw[24]&!raw[26])),(raw[24]&!raw[26]),((!raw[13]&raw[38])&raw[12])};
wire [63:0] lut1=64'h0000000000000001;
wire [5:0] key1={(raw[21]&!raw[42]),(raw[34]^raw[41]),(!(raw[29]^raw[43])),(raw[27]|!raw[40]),(raw[6]&raw[45]),(!(raw[24]^raw[42]))};
wire [63:0] lut2=64'h0040400000400800;
wire [5:0] key2={raw[41],(raw[22]|!(raw[8]|raw[34])),(raw[8]|raw[34]),raw[42],(!(raw[22]&raw[38])),(raw[43]^raw[21])};
wire [63:0] lut3=64'h0000404400048040;
wire [5:0] key3={(raw[35]|raw[47]),raw[37],(raw[27]^raw[41]),(raw[44]&!raw[37]),(!(raw[42]&raw[4])),(raw[43]^raw[24])};
wire [63:0] lut4=64'h0000000000000108;
wire [5:0] key4={raw[38],raw[32],(!(raw[42]&raw[1])),(raw[33]&raw[41]),raw[20],(raw[35]^raw[44])};
wire [63:0] lut5=64'h0080008001020000;
wire [5:0] key5={(raw[27]|raw[24]),(raw[47]|!raw[24]),raw[40],(raw[33]&!raw[8]),(!raw[42]&raw[30]),(raw[41]|!raw[43])};
wire [63:0] lut6=64'h00000100000036c0;
wire [5:0] key6={(raw[21]&!raw[46]),(raw[35]&(!(raw[41]^raw[46]))),(!(raw[41]^raw[46])),raw[42],(raw[40]&!raw[37]),raw[8]};
wire [63:0] lut7=64'h000000008200c200;
wire [5:0] key7={raw[34],(raw[1]|raw[32]),(!raw[0]|raw[0]),raw[42],raw[44],(!(raw[42]&raw[20]))};
wire [63:0] lut8=64'h0000000020480000;
wire [5:0] key8={(!(raw[25]^raw[9])),(!((raw[25]&!raw[14])&(!(raw[35]^(raw[45]^raw[29]))))),raw[31],(!(raw[35]^(raw[45]^raw[29]))),(!(raw[45]^raw[30])),(raw[40]|!raw[38])};
wire [63:0] lut9=64'h0102001401020010;
wire [5:0] key9={raw[10],(raw[47]|raw[43]),(raw[44]&!raw[0]),(raw[38]&!raw[24]),raw[21],raw[47]};
wire [63:0] lut10=64'h0002000000080020;
wire [5:0] key10={(raw[44]&!raw[18]),((raw[44]&!raw[18])|raw[27]),(raw[37]^raw[36]),raw[36],(!raw[40]&raw[28]),(raw[24]|!raw[34])};
wire [63:0] lut11=64'h0108000080400000;
wire [5:0] key11={(raw[37]|raw[35]),(!raw[35]|raw[9]),(raw[27]&!raw[35]),raw[33],(raw[24]^raw[34]),raw[24]};
wire [63:0] lut12=64'h000051070000c431;
wire [5:0] key12={(!(raw[26]^raw[47])),raw[22],raw[20],(!(raw[9]^raw[42])),(!raw[37]&raw[5]),(!raw[1]&raw[42])};
wire [63:0] lut13=64'h0001000101010d12;
wire [5:0] key13={(raw[30]&!raw[31]),(raw[46]^raw[25]),raw[41],raw[24],(!raw[15]&raw[45]),(raw[44]^raw[40])};
wire [63:0] lut14=64'h0000000000001000;
wire [5:0] key14={raw[32],raw[38],(!(raw[10]&(!raw[22]&raw[26]))),(raw[47]|!raw[29]),raw[47],(raw[7]&!raw[20])};
wire [63:0] lut15=64'h0d000d8204000d86;
wire [5:0] key15={(!raw[30]&raw[16]),(!(raw[33]^raw[42])),(!(raw[43]^(raw[23]|raw[45]))),(raw[23]|raw[45]),raw[40],(!raw[44]|raw[6])};
wire [63:0] lut16=64'h0000000004400010;
wire [5:0] key16={(!raw[35]&raw[38]),(raw[46]^raw[23]),(!(raw[20]^raw[43])),(raw[20]^raw[38]),(raw[35]|raw[42]),(raw[45]^raw[32])};
wire [63:0] lut17=64'h0000000c00004023;
wire [5:0] key17={raw[37],(raw[33]^raw[34]),(raw[43]&raw[1]),raw[40],(raw[42]^raw[36]),(!(raw[26]^raw[20]))};
wire [63:0] lut18=64'h00520c81000003e4;
wire [5:0] key18={(raw[30]^(!raw[43]|raw[29])),(!((raw[30]^(!(raw[41]^raw[40])))^raw[34])),raw[33],(raw[44]^raw[32]),raw[8],raw[1]};
wire [63:0] lut19=64'h0005050800020000;
wire [5:0] key19={raw[8],(raw[40]|raw[40]),(raw[29]^raw[22]),(raw[9]&raw[26]),raw[9],raw[43]};
wire [63:0] lut20=64'h0200040502001014;
wire [5:0] key20={(raw[20]&!raw[45]),(raw[37]^raw[30]),(raw[8]|raw[11]),raw[46],raw[42],raw[36]};
wire [63:0] lut21=64'h0000200000010010;
wire [5:0] key21={raw[24],raw[32],(!raw[36]&raw[25]),(raw[23]^raw[24]),raw[27],raw[25]};
wire [63:0] lut22=64'h0000000000400040;
wire [5:0] key22={raw[39],(!raw[12]&(raw[46]|!raw[38])),(raw[32]&!raw[20]),(raw[46]|!raw[38]),(raw[26]|!raw[29]),(raw[26]|raw[44])};
wire [63:0] lut23=64'h51400042101d0000;
wire [5:0] key23={(!(raw[4]&raw[34])),(!raw[27]|raw[35]),(raw[31]|raw[23]),(raw[8]&!raw[35]),raw[21],(raw[36]|raw[25])};
wire [63:0] lut24=64'h0004400500520000;
wire [5:0] key24={raw[33],(raw[43]|raw[5]),raw[27],(raw[31]|raw[37]),(!raw[41]&raw[13]),raw[43]};
wire [63:0] lut25=64'h0000000200031430;
wire [5:0] key25={raw[29],(raw[4]&raw[34]),raw[44],(raw[35]^raw[45]),(!raw[1]&raw[47]),(raw[8]^raw[25])};
wire [63:0] lut26=64'h0000000000800040;
wire [5:0] key26={(!(raw[38]^raw[36])),raw[36],(!raw[26]&raw[45]),(raw[8]|raw[9]),(!raw[41]|raw[37]),raw[37]};
wire [63:0] lut27=64'h4400449840111080;
wire [5:0] key27={(raw[4]|raw[36]),raw[18],raw[43],(raw[26]|!raw[14]),raw[8],(raw[21]&!raw[44])};
wire [63:0] lut28=64'h0000000000080000;
wire [5:0] key28={raw[30],(!raw[8]|raw[28]),(raw[36]|!raw[2]),raw[43],(!(raw[28]^raw[2])),raw[27]};
wire [63:0] lut29=64'h0800000800400000;
wire [5:0] key29={(raw[33]|raw[45]),(raw[8]|raw[28]),(raw[46]^raw[42]),(raw[23]^raw[32]),(raw[9]|raw[44]),raw[46]};
wire [63:0] lut30=64'h0000001000020000;
wire [5:0] key30={raw[34],(raw[44]^raw[41]),(raw[42]&!raw[28]),(raw[4]&raw[33]),(raw[14]&raw[43]),raw[44]};
wire [63:0] lut31=64'h0000000000000230;
wire [5:0] key31={raw[38],(raw[30]&raw[31]),raw[47],(raw[4]|raw[3]),(raw[25]&raw[24]),(!raw[6]|raw[5])};
wire [63:0] lut32=64'h301000c020100480;
wire [5:0] key32={(raw[3]^raw[5]),(raw[44]|raw[33]),raw[1],(raw[40]|!raw[24]),(raw[24]|!raw[42]),raw[5]};
wire [63:0] lut33=64'h500a080275021802;
wire [5:0] key33={raw[5],raw[0],(!(raw[43]^raw[38])),raw[22],raw[7],(!(raw[25]^raw[21]))};
wire [63:0] lut34=64'h3016000670120002;
wire [5:0] key34={raw[3],(raw[10]&!raw[47]),(raw[27]|raw[4]),(raw[44]^raw[33]),(raw[37]^(!(raw[27]&raw[8]))),(raw[34]|raw[5])};
wire [63:0] lut35=64'h100280041c228464;
wire [5:0] key35={(raw[10]&!raw[1]),raw[8],(raw[20]&!raw[46]),raw[43],raw[42],(!raw[9]|raw[34])};
wire [63:0] lut36=64'h2180840402028080;
wire [5:0] key36={(!(raw[41]^raw[33])),raw[17],(raw[47]|!raw[12]),(raw[46]^raw[34]),(raw[11]^raw[26]),(!(raw[37]^raw[4]))};
wire [63:0] lut37=64'h405000044a1a8840;
wire [5:0] key37={(raw[11]&!raw[44]),(raw[18]|raw[2]),raw[9],(raw[47]^raw[37]),(!(raw[37]^raw[18])),(!(!raw[24]|raw[32])|raw[12])};
wire [63:0] lut38=64'h050850804a7e0924;
wire [5:0] key38={(!((raw[40]&!raw[46])^raw[42])),raw[7],raw[41],(raw[43]^raw[36]),(!(raw[20]^raw[7])),(raw[40]&!raw[46])};
wire [63:0] lut39=64'h0400200014000000;
wire [5:0] key39={raw[10],(!raw[47]|raw[5]),(!raw[35]|raw[41]),(!(raw[20]^raw[26])),raw[20],raw[47]};
wire [63:0] lut40=64'h03442b46c8082023;
wire [5:0] key40={(raw[28]^raw[45]),(raw[35]|!raw[12]),(raw[44]|raw[43]),(!(raw[15]^raw[12])),(!(raw[37]^raw[46])),(!raw[2]|raw[40])};
wire [63:0] lut41=64'h00a3000030002044;
wire [5:0] key41={raw[21],(raw[34]|raw[24]),raw[25],(raw[1]^raw[30]),raw[30],(raw[23]|!raw[3])};
wire [63:0] lut42=64'h0000040500005a00;
wire [5:0] key42={(raw[21]^raw[45]),raw[20],(raw[10]|!raw[37]),(raw[20]|raw[8]),(raw[11]|raw[19]),raw[22]};
wire [63:0] lut43=64'h0040000000804411;
wire [5:0] key43={(raw[40]^raw[22]),raw[21],(!raw[41]&raw[38]),(!raw[8]|raw[24]),(!raw[26]|raw[42]),(!raw[40]&raw[34])};
wire [63:0] lut44=64'h00800400001200c2;
wire [5:0] key44={raw[44],(raw[27]|raw[8]),(raw[30]^raw[46]),raw[4],(!(raw[35]^raw[37])),raw[19]};
wire [63:0] lut45=64'h0050005a0010c000;
wire [5:0] key45={(!(raw[3]&(!(raw[32]^raw[26])))),raw[45],raw[31],(!(raw[32]^raw[26])),(!(raw[4]&raw[1])),(!(raw[39]^raw[46]))};
wire [63:0] lut46=64'h0300201003002024;
wire [5:0] key46={(!(raw[18]^raw[16])),raw[25],(!(raw[46]^(!raw[37]&raw[43]))),(raw[1]&!raw[26]),(!raw[37]&raw[43]),raw[18]};
wire [63:0] lut47=64'h11201100a800a800;
wire [5:0] key47={raw[9],(!raw[39]|raw[25]),(!(raw[3]&(raw[27]^raw[28]))),(!raw[2]&raw[12]),(raw[30]^raw[21]),raw[31]};
wire [63:0] lut48=64'h5200980246220306;
wire [5:0] key48={raw[2],(raw[11]&!raw[25]),(!(raw[36]^raw[8])),(raw[27]|raw[6]),raw[13],raw[40]};
wire [63:0] lut49=64'h0001020100050001;
wire [5:0] key49={raw[40],(raw[8]^raw[46]),(!(raw[41]^raw[42])),raw[37],raw[45],raw[43]};
wire [63:0] lut50=64'h2868802080608000;
wire [5:0] key50={raw[0],(!(raw[4]^raw[47])),(raw[35]|raw[39]),(!raw[22]|raw[21]),(!(raw[26]^raw[29])),(!(raw[4]&raw[44]))};
wire [63:0] lut51=64'h6020646e07849080;
wire [5:0] key51={raw[24],raw[36],raw[8],(!raw[33]|raw[12]),(raw[37]|raw[27]),raw[30]};
wire [63:0] lut52=64'h0000040201260628;
wire [5:0] key52={(raw[31]|raw[24]),raw[4],raw[30],(raw[40]^raw[46]),raw[27],(!(raw[11]^raw[42]))};
wire [63:0] lut53=64'h3010021010000230;
wire [5:0] key53={(raw[43]^raw[44]),(raw[41]|raw[40]),(raw[8]|(!raw[13]&raw[29])),(!(raw[42]^raw[43])),(!raw[13]&raw[29]),(!(raw[4]^raw[42]))};
wire [63:0] lut54=64'h02004102120e0608;
wire [5:0] key54={(raw[47]|!raw[14]),(!(raw[10]^raw[40])),raw[42],raw[46],raw[4],(raw[47]^raw[41])};
wire [63:0] lut55=64'h00000402000c0000;
wire [5:0] key55={(!(raw[35]^raw[11])),(raw[0]&!raw[39]),raw[26],(raw[44]&!raw[30]),(!(raw[23]^raw[38])),raw[19]};
wire [63:0] lut56=64'h5000060008128819;
wire [5:0] key56={(raw[13]^raw[43]),raw[43],(raw[37]|raw[11]),(!raw[12]&raw[9]),(raw[41]&!raw[39]),raw[42]};
wire [63:0] lut57=64'h0000002800000001;
wire [5:0] key57={raw[20],raw[29],raw[35],(raw[12]|raw[32]),(raw[8]&!raw[12]),(!raw[37]|raw[7])};
wire [63:0] lut58=64'h0004000008000000;
wire [5:0] key58={(!raw[24]&raw[47]),(!(raw[23]&(raw[42]|raw[33]))),raw[34],(raw[41]&!raw[45]),(raw[42]|raw[33]),raw[33]};
wire [63:0] lut59=64'h80a080e0324053c0;
wire [5:0] key59={(raw[21]^raw[26]),(raw[13]^raw[47]),(!raw[37]|raw[32]),(!(raw[45]&raw[3])),raw[4],(!(raw[34]^raw[8]))};
wire [63:0] lut60=64'h0012000210441000;
wire [5:0] key60={raw[31],(raw[39]|!raw[0]),raw[47],(raw[3]^raw[46]),raw[46],((raw[37]|raw[40])&!raw[40])};
wire [63:0] lut61=64'h0000801078100044;
wire [5:0] key61={(raw[37]&!raw[4]),raw[44],(!(raw[19]^raw[47])),(!(raw[45]^raw[4])),(raw[28]|!raw[5]),(raw[47]|raw[7])};
wire [63:0] lut62=64'h00248404003400b0;
wire [5:0] key62={(raw[47]^raw[1]),raw[10],(raw[26]^raw[41]),(!(raw[28]^raw[43])),(!(raw[8]&raw[25])),(raw[40]|raw[2])};
wire [63:0] lut63=64'h0303030309010d20;
wire [5:0] key63={raw[19],(!raw[28]&raw[4]),raw[18],(raw[46]^raw[43]),(raw[47]|!raw[44]),raw[10]};
wire [63:0] lut64=64'h0082000001002000;
wire [5:0] key64={(raw[22]^raw[34]),(!(raw[8]^raw[5])),(!(raw[38]^raw[21])),(raw[8]|raw[36]),raw[8],(!(raw[26]^raw[35]))};
wire [63:0] lut65=64'h0846000012068020;
wire [5:0] key65={raw[41],(raw[5]^raw[37]),raw[9],(!(raw[14]^raw[44])),(!raw[42]|raw[22]),(!(raw[5]&(!raw[40]|raw[28])))};
wire [63:0] lut66=64'h000004000c020002;
wire [5:0] key66={raw[43],(raw[10]^raw[31]),(!(raw[14]^raw[37])),(!raw[46]&raw[41]),(raw[40]|raw[44]),(raw[41]|raw[38])};
wire [63:0] lut67=64'h1d30404011302623;
wire [5:0] key67={raw[10],(raw[30]|raw[25]),(!(raw[39]&(raw[4]^raw[17]))),raw[3],(raw[28]^raw[24]),(!raw[43]&raw[16])};
wire [63:0] lut68=64'h0050000a000c0418;
wire [5:0] key68={((!raw[43]&raw[30])^raw[28]),(!raw[43]&raw[30]),(raw[45]&!raw[33]),(!raw[28]&raw[34]),(!(raw[25]^raw[27])),(raw[46]|raw[21])};
wire [63:0] lut69=64'h8840000021200105;
wire [5:0] key69={raw[43],(!raw[47]|raw[31]),raw[19],(raw[2]&raw[9]),raw[42],(raw[1]|raw[23])};
wire [63:0] lut70=64'h24c0440100004813;
wire [5:0] key70={(raw[5]|raw[46]),raw[42],(!(raw[0]^raw[2])),(raw[2]&!raw[32]),(!(raw[27]^raw[0])),(raw[31]|raw[45])};
wire [63:0] lut71=64'h00880000001311e0;
wire [5:0] key71={raw[47],raw[44],(raw[33]&(!(raw[39]&raw[19]))),(!(raw[20]^raw[27])),(!raw[19]&raw[13]),raw[10]};
wire [63:0] lut72=64'h0252050c00400402;
wire [5:0] key72={(raw[41]^raw[8]),(raw[42]|!raw[46]),(raw[29]^raw[1]),raw[28],(!(raw[0]&raw[8])),(!(raw[2]^raw[29]))};
wire [63:0] lut73=64'h01a27208100d65a2;
wire [5:0] key73={(!((!(raw[0]^raw[25]))^raw[36])),(!(raw[0]^raw[25])),raw[37],(!raw[23]&raw[3]),(!raw[25]&raw[7]),(raw[45]|raw[4])};
wire [63:0] lut74=64'h2208320c20402211;
wire [5:0] key74={raw[12],(raw[47]|raw[7]),(raw[32]|raw[35]),raw[6],raw[34],(raw[22]|raw[9])};
wire [63:0] lut75=64'h050152080001500e;
wire [5:0] key75={raw[0],raw[43],raw[1],raw[25],(raw[32]^raw[19]),raw[33]};
wire [63:0] lut76=64'ha2b14224518451a0;
wire [5:0] key76={(raw[43]^raw[35]),raw[2],(raw[4]^raw[1]),(!(raw[43]^raw[8])),(raw[33]^raw[19]),(raw[1]^raw[33])};
wire [63:0] lut77=64'h88000000201044cc;
wire [5:0] key77={raw[45],(!(raw[47]^raw[25])),(raw[1]|raw[1]),(!raw[6]&raw[11]),(!raw[34]|raw[4]),(!(raw[0]^(raw[0]&!raw[3])))};
wire [63:0] lut78=64'h0002020208200103;
wire [5:0] key78={raw[20],raw[14],(raw[12]&raw[0]),raw[47],raw[25],(raw[33]|!raw[38])};
wire [63:0] lut79=64'h000001000a000002;
wire [5:0] key79={(raw[26]^raw[32]),(raw[46]&!raw[37]),(raw[9]^raw[27]),raw[33],raw[40],(raw[28]|raw[45])};
wire [63:0] lut80=64'h5005405482002380;
wire [5:0] key80={(raw[31]^raw[20]),raw[8],(!(raw[40]&raw[43])),(raw[41]^raw[35]),((!(raw[46]^raw[20]))^raw[5]),(!(raw[46]^raw[20]))};
wire [63:0] lut81=64'h0340008000008000;
wire [5:0] key81={(raw[28]|raw[5]),(!(!raw[28]|raw[37])|raw[42]),(raw[47]|!raw[45]),raw[2],(!raw[28]|raw[37]),(raw[35]|!raw[13])};
wire [63:0] lut82=64'h00002000001bc280;
wire [5:0] key82={(raw[36]&!raw[21]),(raw[42]&!raw[43]),(!(raw[10]^raw[21])),(raw[23]|!raw[11]),raw[41],(raw[40]|!raw[6])};
wire [63:0] lut83=64'h14881c50149b5083;
wire [5:0] key83={raw[12],(!raw[45]&raw[18]),(raw[35]|raw[1]),(raw[31]|!raw[42]),(raw[20]|!raw[11]),(raw[44]&raw[43])};
wire [63:0] lut84=64'h0010000000000001;
wire [5:0] key84={(raw[42]|raw[24]),raw[47],raw[25],(!(raw[35]^raw[23])),raw[34],raw[43]};
wire [63:0] lut85=64'h0044400814034480;
wire [5:0] key85={raw[47],(!raw[12]&raw[17]),(!raw[38]&raw[18]),(raw[0]&raw[42]),(!raw[45]|raw[36]),(raw[41]|raw[43])};
wire [63:0] lut86=64'h4021442041011020;
wire [5:0] key86={raw[12],(raw[31]|raw[0]),raw[5],(!(raw[42]^raw[47])),(!raw[21]&raw[46]),(raw[31]|raw[34])};
wire [63:0] lut87=64'he96010008ac24004;
wire [5:0] key87={(!(raw[18]^raw[2])),((raw[44]&!raw[32])|raw[30]),(!(raw[5]^raw[22])),(!(raw[1]^raw[40])),(raw[18]&!raw[47]),(raw[46]&!raw[38])};
wire [63:0] lut88=64'h0000000010840000;
wire [5:0] key88={(raw[47]&!raw[22]),(raw[0]|!(raw[32]^raw[22])),raw[25],(!(raw[29]^raw[47])),(!raw[24]|raw[38]),(raw[32]^raw[22])};
wire [63:0] lut89=64'h0080408070c24040;
wire [5:0] key89={(raw[11]^raw[41]),(!raw[7]|raw[26]),(raw[32]|raw[8]),(!(!(raw[33]^raw[4]))|raw[7]),(raw[18]|raw[24]),(!raw[42]&raw[10])};
wire [63:0] lut90=64'h05030428800b2602;
wire [5:0] key90={(!(raw[19]^raw[28])),raw[2],(((!raw[2]&raw[29])^(!raw[2]&raw[29]))^raw[40]),(raw[28]|!raw[42]),(raw[21]|raw[13]),(!(raw[42]&raw[9]))};
wire [63:0] lut91=64'h0040100c00001002;
wire [5:0] key91={(!(raw[36]^raw[0])),(raw[38]&!raw[45]),(raw[26]|raw[46]),(!(raw[34]^raw[36])),(raw[20]|!raw[18]),raw[36]};
wire [63:0] lut92=64'h0800000183810440;
wire [5:0] key92={raw[43],((raw[7]|raw[5])|!raw[10]),(!(raw[47]^raw[10])),raw[22],(!raw[16]|raw[39]),(raw[7]|raw[5])};
wire [63:0] lut93=64'h81020d0f20508104;
wire [5:0] key93={(!(raw[9]^raw[33])),(!raw[4]|raw[37]),(raw[47]|!raw[39]),(!(raw[46]^raw[34])),(raw[3]^raw[19]),(raw[1]&!raw[37])};
wire [63:0] lut94=64'h005e6204301c4124;
wire [5:0] key94={(raw[0]|!raw[11]),(raw[13]|raw[2]),(!(raw[47]^raw[1])),(raw[42]^raw[41]),(!(raw[34]^raw[8])),(raw[43]&!raw[32])};
wire [63:0] lut95=64'he70a040340d16450;
wire [5:0] key95={(raw[6]|raw[7]),(raw[0]|raw[45]),(raw[41]|raw[26]),(raw[36]|raw[13]),(raw[25]|!raw[8]),raw[43]};
wire [63:0] lut96=64'h33060209005428b4;
wire [5:0] key96={raw[41],raw[7],(raw[19]|(raw[20]&!raw[44])),raw[18],(raw[36]|raw[1]),(raw[43]&!raw[21])};
wire [63:0] lut97=64'ha15a810404424688;
wire [5:0] key97={raw[45],(raw[34]^raw[15]),(raw[37]|raw[46]),(raw[42]|raw[39]),(!((!(raw[38]^raw[36]))^raw[5])),(!raw[8]&raw[18])};
wire [63:0] lut98=64'h2780060000060a48;
wire [5:0] key98={(!raw[21]&raw[8]),(raw[18]|!raw[6]),(!raw[45]&raw[42]),(raw[41]|raw[25]),(raw[9]^raw[47]),(raw[36]|!raw[46])};
wire [63:0] lut99=64'h2223201006490020;
wire [5:0] key99={(raw[40]|raw[38]),raw[44],(!(raw[7]^raw[16])),(!raw[19]|raw[30]),raw[43],(!((!raw[22]|raw[13])&raw[16]))};
wire [63:0] lut100=64'hb2c090c10160286c;
wire [5:0] key100={(raw[1]|raw[10]),(!(raw[24]^raw[16])),raw[24],((raw[5]|raw[30])^raw[3]),(raw[31]^raw[3]),(raw[5]|raw[30])};
wire [63:0] lut101=64'h0140080000208c54;
wire [5:0] key101={(raw[1]^raw[25]),raw[0],raw[40],(raw[19]^raw[47]),(raw[26]^raw[46]),raw[8]};
wire [63:0] lut102=64'h00440a4022111200;
wire [5:0] key102={raw[3],(raw[11]&!raw[45]),(raw[43]|raw[6]),(raw[16]|!(raw[18]|!raw[26])),raw[31],raw[6]};
wire [63:0] lut103=64'h434008910880604f;
wire [5:0] key103={(raw[44]&raw[10]),raw[45],(raw[19]^raw[46]),raw[20],(!(raw[46]&raw[46])),(!raw[6]|raw[35])};
wire [63:0] lut104=64'h9088022519088840;
wire [5:0] key104={(raw[2]|raw[19]),raw[33],(raw[44]|raw[20]),(!(raw[36]^raw[5])),(raw[40]|!raw[30]),(raw[27]^raw[37])};
wire [63:0] lut105=64'h60418182001110e2;
wire [5:0] key105={(raw[41]|!raw[30]),(raw[24]|raw[23]),raw[27],(raw[18]|!raw[34]),raw[28],raw[33]};
wire [63:0] lut106=64'h010c01008700b4c0;
wire [5:0] key106={raw[46],(!(raw[20]^raw[10])),(raw[1]&!raw[24]),raw[25],raw[10],(raw[32]|raw[19])};
wire [63:0] lut107=64'h0000001113000200;
wire [5:0] key107={(!(raw[47]^raw[23])),(!raw[23]&raw[40]),(!(raw[29]^raw[38])),(!raw[33]&raw[0]),raw[36],((raw[38]^raw[42])^raw[38])};
wire [63:0] lut108=64'h000a16182894304b;
wire [5:0] key108={raw[3],(raw[18]^raw[34]),raw[17],(!(raw[46]^raw[28])),(!raw[26]&raw[15]),(raw[26]|!raw[1])};
wire [63:0] lut109=64'h0010000000000000;
wire [5:0] key109={(!(raw[16]&raw[29])),raw[14],raw[29],(raw[30]|!raw[26]),raw[32],raw[23]};
wire [63:0] lut110=64'h110054811a925041;
wire [5:0] key110={(raw[41]|raw[3]),(!raw[14]|raw[27]),(raw[41]|raw[25]),(raw[31]|raw[37]),(!raw[5]|raw[45]),(raw[39]|raw[43])};
wire [63:0] lut111=64'h4090d22270311304;
wire [5:0] key111={(raw[37]|raw[42]),raw[21],(!raw[15]|raw[22]),(raw[6]|(raw[46]^raw[5])),(!(raw[5]^raw[31])),(raw[13]|raw[36])};
wire [63:0] lut112=64'h610000625604808c;
wire [5:0] key112={(!(raw[28]^raw[7])),(raw[24]|raw[30]),(!(raw[26]^raw[12])),raw[13],raw[34],(raw[37]|raw[41])};
wire [63:0] lut113=64'h18409a0826904012;
wire [5:0] key113={(!(raw[41]^raw[0])),(raw[44]&raw[44]),(raw[0]^raw[9]),raw[2],(raw[22]|!raw[9]),(!(raw[37]^raw[42]))};
wire [63:0] lut114=64'h025b20006d800404;
wire [5:0] key114={raw[13],(!(raw[46]^raw[6])),(raw[37]|raw[7]),(raw[16]&!raw[27]),raw[44],(raw[41]|raw[20])};
wire [63:0] lut115=64'h0084801810c104a0;
wire [5:0] key115={raw[1],raw[37],(raw[36]|raw[40]),(!raw[39]|raw[25]),raw[7],raw[34]};
wire [63:0] lut116=64'h000012861300248c;
wire [5:0] key116={raw[37],raw[46],(raw[3]^raw[42]),(!(raw[8]^raw[7])),raw[34],(!(raw[14]^raw[25]))};
wire [63:0] lut117=64'h4d32220440ab304e;
wire [5:0] key117={(raw[43]&raw[44]),(raw[30]|!raw[42]),(!(raw[38]^raw[5])),(raw[10]|raw[25]),raw[20],(!raw[9]|raw[3])};
wire [63:0] lut118=64'h79e46030819293d8;
wire [5:0] key118={raw[33],(raw[32]^(raw[8]|!raw[14])),(!(raw[15]^raw[7])),(!(raw[10]^raw[30])),(!(!(raw[10]^raw[36]))|raw[47]),(raw[17]|raw[4])};
wire [63:0] lut119=64'h30c0000142ba000d;
wire [5:0] key119={(raw[41]^raw[20]),(raw[46]|!raw[43]),(raw[37]^raw[46]),(raw[29]|!raw[6]),(raw[45]|!raw[9]),raw[5]};
wire [63:0] lut120=64'h1008400341080000;
wire [5:0] key120={(!(raw[18]^raw[36])),(!(raw[15]^(!(raw[43]^raw[45])))),(!(raw[43]^raw[45])),(!raw[45]&raw[42]),(!(raw[44]&raw[41])),raw[45]};
wire [63:0] lut121=64'h4000390000002010;
wire [5:0] key121={raw[42],(raw[46]^raw[31]),raw[44],raw[9],(!(raw[22]^raw[47])),raw[20]};
wire [63:0] lut122=64'h005010240010c120;
wire [5:0] key122={(raw[14]^raw[0]),((raw[34]&!raw[7])&raw[34]),(!raw[26]&(raw[38]^raw[45])),(!(raw[4]^raw[35])),(raw[40]|raw[3]),(raw[44]&!raw[4])};
wire [63:0] lut123=64'h1a0c495240000e00;
wire [5:0] key123={(!raw[4]|raw[21]),(raw[19]^raw[18]),(!raw[13]|raw[47]),raw[43],(!(raw[44]^raw[18])),(raw[47]^raw[31])};
wire [63:0] lut124=64'h1440925101188882;
wire [5:0] key124={(raw[28]|raw[45]),(!(raw[15]^raw[47])),(!raw[27]|raw[47]),(raw[36]^raw[5]),(!(raw[37]^raw[4])),(raw[41]|raw[25])};
wire [63:0] lut125=64'h0060012d0020541e;
wire [5:0] key125={(!raw[12]|raw[32]),raw[34],(raw[40]|raw[41]),(!raw[42]|raw[26]),(raw[16]|raw[36]),(raw[13]|raw[41])};
wire [63:0] lut126=64'h544a386a02580918;
wire [5:0] key126={(!(raw[11]^raw[31])),raw[0],raw[15],raw[41],(raw[6]|raw[31]),(raw[43]^raw[5])};
wire [63:0] lut127=64'h2b06a10080220856;
wire [5:0] key127={raw[45],(raw[22]^raw[46]),(!(raw[41]^raw[25])),raw[14],raw[15],(raw[18]|!raw[1])};
wire [63:0] lut128=64'h000205834020610a;
wire [5:0] key128={(!(raw[40]^raw[14])),(raw[46]|!raw[8]),(!raw[36]&raw[42]),(raw[47]|raw[43]),(!(raw[35]^raw[19])),raw[41]};
wire [63:0] lut129=64'h0001420120002030;
wire [5:0] key129={(!raw[27]|raw[24]),raw[36],(raw[8]|raw[37]),(!raw[24]|raw[6]),(!raw[7]&raw[46]),(raw[33]|raw[28])};
wire [63:0] lut130=64'h583000000000000c;
wire [5:0] key130={(!(raw[37]^raw[26])),(raw[24]|raw[43]),raw[12],raw[43],(raw[13]^raw[34]),(raw[19]^raw[31])};
wire [63:0] lut131=64'h01824f83c84ac201;
wire [5:0] key131={raw[18],raw[10],raw[16],(!(raw[32]^raw[27])),raw[37],(!(raw[43]^raw[8]))};
wire [63:0] lut132=64'ha1502211a0004010;
wire [5:0] key132={(!(raw[45]^raw[10])),(!(raw[38]^raw[19])),(!(raw[44]^raw[35])),(raw[17]^raw[21]),(raw[45]|raw[21]),raw[22]};
wire [63:0] lut133=64'h0620b04b883845aa;
wire [5:0] key133={(raw[10]^raw[43]),(raw[25]|raw[13]),raw[44],(raw[1]|raw[18]),(!(raw[19]^raw[17])),(!(raw[22]^raw[0]))};
wire [63:0] lut134=64'h0148480252500909;
wire [5:0] key134={raw[6],(raw[45]^raw[5]),(!(raw[18]&raw[18])),(raw[46]^raw[37]),raw[11],(raw[43]&raw[9])};
wire [63:0] lut135=64'h0282009f06a40203;
wire [5:0] key135={(raw[2]|raw[30]),(!(raw[24]^raw[40])),raw[1],(raw[8]&!raw[1]),raw[20],(!raw[24]&raw[42])};
wire [63:0] lut136=64'h60582c2062280621;
wire [5:0] key136={raw[1],(raw[20]^raw[37]),raw[41],(raw[6]|!raw[19]),(raw[24]|!raw[42]),(raw[30]|(raw[46]|!raw[47]))};
wire [63:0] lut137=64'h400e00aa00500a10;
wire [5:0] key137={(raw[37]|raw[13]),(raw[2]^raw[5]),raw[47],(raw[5]^raw[29]),raw[19],raw[1]};
wire [63:0] lut138=64'h2460242124202020;
wire [5:0] key138={(!(raw[13]&raw[2])),(raw[30]|!raw[17]),raw[3],(raw[45]^raw[28]),raw[31],raw[27]};
wire [63:0] lut139=64'h4019148300860824;
wire [5:0] key139={(!(raw[7]^raw[37])),(!((raw[13]^raw[9])^raw[29])),(!raw[13]&raw[41]),(raw[3]|raw[39]),(raw[8]^raw[31]),raw[7]};
wire [63:0] lut140=64'h26212b8189202007;
wire [5:0] key140={raw[15],raw[14],(raw[3]|!raw[34]),(raw[9]&!raw[45]),(raw[5]^raw[25]),(raw[39]|raw[45])};
wire [63:0] lut141=64'h0104002c01020030;
wire [5:0] key141={(!raw[3]|(raw[47]|raw[21])),(raw[39]|raw[46]),(raw[25]&!raw[40]),(raw[22]^raw[45]),(raw[47]^raw[29]),raw[42]};
wire [63:0] lut142=64'h000ee12001120400;
wire [5:0] key142={(!(raw[37]^raw[40])),(!(raw[5]^raw[38])),(raw[42]|raw[22]),(raw[31]^raw[43]),(raw[16]|raw[6]),raw[13]};
wire [63:0] lut143=64'h0042041308040013;
wire [5:0] key143={(raw[20]^raw[45]),(raw[24]|!(!(raw[8]^raw[41]))),raw[30],raw[42],(!(raw[47]^raw[25])),(raw[8]^raw[36])};
wire [63:0] lut144=64'h023201111339120d;
wire [5:0] key144={(raw[28]|raw[10]),(!(raw[7]^raw[47])),(raw[40]^raw[31]),(raw[6]^raw[40]),(!(raw[41]^raw[42])),raw[12]};
wire [63:0] lut145=64'h0208000402400000;
wire [5:0] key145={((raw[30]^raw[29])|!raw[5]),(!raw[31]|raw[40]),raw[9],(raw[36]&!raw[17]),(!raw[33]|raw[24]),raw[34]};
wire [63:0] lut146=64'h0322028c0a430830;
wire [5:0] key146={(!((raw[7]&!raw[21])^raw[43])),(raw[26]^raw[1]),(!((!(raw[3]^raw[40]))&raw[44])),(raw[43]^raw[12]),(raw[0]^raw[22]),(raw[22]|raw[40])};
wire [63:0] lut147=64'h0000000040000003;
wire [5:0] key147={(raw[7]^raw[4]),(raw[29]&!raw[28]),(!(raw[31]^raw[34])),(raw[29]|raw[30]),(raw[9]&!raw[41]),raw[14]};
wire [63:0] lut148=64'hd52984920d04a366;
wire [5:0] key148={(!(raw[42]^raw[33])),raw[16],raw[44],raw[13],raw[3],(!(!(raw[11]&raw[27]))|raw[43])};
wire [63:0] lut149=64'h2020604100202041;
wire [5:0] key149={(!raw[39]|raw[28]),(raw[43]|raw[17]),raw[10],(!(raw[8]&raw[37])),raw[26],raw[36]};
wire [63:0] lut150=64'h160c14103a014034;
wire [5:0] key150={raw[9],(!(raw[40]^raw[13])),raw[41],((raw[26]&!raw[19])|raw[8]),raw[43],raw[7]};
wire [63:0] lut151=64'h0200020001028002;
wire [5:0] key151={raw[47],(raw[4]^raw[9]),(!(raw[9]^raw[34])),raw[36],(raw[37]&raw[37]),(raw[15]|!raw[25])};
wire [63:0] lut152=64'h004040a540a5140a;
wire [5:0] key152={raw[34],(!raw[21]&raw[37]),(raw[44]^raw[22]),(!(raw[28]^raw[21])),(raw[22]|raw[39]),raw[25]};
wire [63:0] lut153=64'h4040048404844808;
wire [5:0] key153={(raw[31]^raw[22]),raw[36],raw[12],(raw[23]|!raw[28]),(!(raw[44]&raw[2])),(raw[34]&raw[9])};
wire [63:0] lut154=64'h0001011c010014c0;
wire [5:0] key154={(raw[37]&!raw[45]),raw[36],(raw[28]^raw[42]),raw[31],(raw[27]|(!raw[28]&raw[34])),(!raw[28]&raw[34])};
wire [63:0] lut155=64'h00002121a0608682;
wire [5:0] key155={(raw[22]|raw[37]),raw[27],raw[14],(raw[32]|!raw[31]),raw[28],(raw[25]^raw[24])};
wire [63:0] lut156=64'h40000800802404a4;
wire [5:0] key156={raw[34],raw[10],raw[33],(!(raw[33]^raw[27])),(!(raw[25]^raw[45])),raw[21]};
wire [63:0] lut157=64'h4400411342070878;
wire [5:0] key157={(raw[25]^raw[30]),(!raw[44]&raw[36]),raw[11],raw[27],raw[33],(raw[4]|raw[44])};
wire [63:0] lut158=64'h0005050a011018a0;
wire [5:0] key158={raw[22],(raw[37]&!raw[25]),(raw[25]|raw[33]),(raw[34]&raw[34]),(!(raw[9]^raw[40])),(!raw[32]&raw[24])};
wire [63:0] lut159=64'h0000580000b90024;
wire [5:0] key159={raw[44],(raw[30]&!raw[8]),raw[46],(raw[41]|raw[27]),(raw[11]^raw[20]),raw[7]};
wire [63:0] lut160=64'h401804900c040004;
wire [5:0] key160={(!(raw[25]^raw[33])),raw[8],raw[27],(raw[28]|raw[36]),(!raw[28]|raw[40]),((raw[34]&!raw[25])^raw[31])};
wire [63:0] lut161=64'h4200040016010100;
wire [5:0] key161={(!raw[21]&raw[0]),(!(raw[31]^raw[33])),(raw[28]^raw[9]),raw[44],(raw[0]&raw[9]),(!raw[32]&raw[37])};
wire [63:0] lut162=64'h4801500048025018;
wire [5:0] key162={(raw[4]|raw[38]),(raw[10]|raw[37]),(raw[37]^raw[47]),raw[44],raw[8],(raw[25]^raw[35])};
wire [63:0] lut163=64'h0810842400009000;
wire [5:0] key163={(raw[30]|raw[21]),(raw[24]&!raw[45]),raw[8],raw[36],raw[22],(!(raw[30]^raw[27]))};
wire [63:0] lut164=64'h209e8340210eab0a;
wire [5:0] key164={(!raw[10]&raw[9]),(raw[20]|raw[5]),(raw[42]^raw[30]),(!raw[36]|raw[37]),(!raw[11]|raw[44]),raw[3]};
wire [63:0] lut165=64'h18040a0080004a00;
wire [5:0] key165={(raw[12]&!raw[43]),(raw[26]|!raw[33]),(!(raw[46]&raw[3])),(raw[35]|raw[37]),(raw[43]|!raw[7]),(raw[34]&!raw[46])};
wire [63:0] lut166=64'h80080442000404a0;
wire [5:0] key166={(raw[3]|raw[5]),((!raw[21]|(raw[9]|!raw[15]))&raw[30]),(raw[14]&raw[10]),(raw[24]|raw[43]),(!(raw[10]&raw[40])),(!(raw[32]^raw[37]))};
wire [63:0] lut167=64'h0022002111100482;
wire [5:0] key167={raw[33],(raw[37]^raw[22]),raw[14],(!(raw[39]^raw[26])),(!raw[38]&raw[25]),raw[36]};
wire [63:0] lut168=64'h6400679890489404;
wire [5:0] key168={(!(raw[25]^raw[46])),(raw[4]^raw[39]),(!(raw[37]^raw[6])),(!(raw[35]^raw[18])),raw[44],((!raw[27]&raw[42])|!raw[12])};
wire [63:0] lut169=64'h0044810000002200;
wire [5:0] key169={(raw[29]|!raw[30]),(raw[12]&!raw[5]),((raw[31]^raw[28])^(!raw[37]&raw[47])),(raw[23]^raw[39]),raw[37],(raw[31]^raw[28])};
wire [63:0] lut170=64'h7211660c8251460c;
wire [5:0] key170={raw[3],(!(raw[37]^raw[38])),(raw[37]^raw[34]),(raw[25]^raw[12]),(raw[43]|!raw[28]),(raw[9]&!raw[31])};
wire [63:0] lut171=64'h009102c030830003;
wire [5:0] key171={(!(raw[9]^raw[28])),(!(raw[11]^raw[31])),raw[31],(!((raw[37]&!raw[7])^raw[44])),raw[27],(raw[10]&!raw[20])};
wire [63:0] lut172=64'h9224c194a5106005;
wire [5:0] key172={raw[24],(raw[25]|!raw[36]),raw[30],(!(raw[21]^raw[38])),(raw[11]^raw[24]),raw[33]};
wire [63:0] lut173=64'h88020111544100a1;
wire [5:0] key173={raw[0],((!raw[43]&raw[40])&raw[40]),raw[7],(raw[2]&!raw[39]),(!(raw[20]^raw[22])),(raw[36]^raw[0])};
wire [63:0] lut174=64'h030011004204ec04;
wire [5:0] key174={raw[31],(!(raw[44]^raw[14])),(raw[20]|!raw[42]),raw[15],(!raw[7]|raw[22]),raw[5]};
wire [63:0] lut175=64'h19004c1109006011;
wire [5:0] key175={(raw[18]|raw[22]),raw[8],(!(raw[20]^raw[47])),raw[7],raw[36],raw[30]};
wire [63:0] lut176=64'h0000b85208004525;
wire [5:0] key176={raw[31],(raw[40]|raw[41]),(!raw[32]&raw[2]),(raw[39]|!(!(raw[41]&raw[24]))),(raw[15]^raw[7]),(!(raw[3]^raw[2]))};
wire [63:0] lut177=64'h08c100004001020e;
wire [5:0] key177={(!raw[34]&raw[12]),(!raw[25]|raw[46]),(!((raw[6]|raw[0])^raw[1])),(raw[44]&!raw[23]),(raw[13]^raw[7]),(raw[6]|raw[0])};
wire [63:0] lut178=64'h0003081000000010;
wire [5:0] key178={(!raw[20]|raw[38]),(!raw[46]&raw[27]),(raw[2]^raw[27]),(raw[13]^raw[22]),(raw[24]|raw[25]),(raw[0]|raw[8])};
wire [63:0] lut179=64'h0007280a00005080;
wire [5:0] key179={(raw[38]|!raw[25]),(raw[37]^raw[23]),(raw[24]&!raw[42]),(!raw[21]|raw[46]),(!(raw[11]^raw[36])),raw[36]};
wire [63:0] lut180=64'h00422202804e108a;
wire [5:0] key180={(!raw[22]&raw[6]),raw[18],(raw[10]|raw[42]),(raw[21]^raw[0]),raw[44],(!(raw[43]^raw[28]))};
wire [63:0] lut181=64'h980551c002040821;
wire [5:0] key181={(!(raw[3]^raw[34])),(raw[20]&!raw[22]),raw[1],(!(raw[9]^raw[32])),(raw[8]&!raw[37]),raw[33]};
wire [63:0] lut182=64'h81120186b8191020;
wire [5:0] key182={(raw[18]&!raw[31]),(raw[26]|!raw[19]),raw[5],raw[40],raw[0],(raw[20]^(!(raw[45]^raw[22])))};
wire [63:0] lut183=64'h440a840000043239;
wire [5:0] key183={(raw[34]&!raw[28]),(raw[8]|raw[14]),(raw[22]^raw[7]),raw[10],(raw[35]|!raw[33]),((raw[29]|!raw[36])&!raw[12])};
wire [63:0] lut184=64'h0000000221100000;
wire [5:0] key184={(raw[46]^raw[35]),(raw[4]|raw[14]),(raw[28]^raw[26]),(raw[33]|raw[30]),(raw[22]&raw[24]),(!(raw[25]^raw[22]))};
wire [63:0] lut185=64'h0060085432244401;
wire [5:0] key185={(raw[18]&!raw[4]),raw[31],(raw[34]|raw[41]),(raw[3]^raw[34]),(!raw[37]&raw[9]),raw[1]};
wire [63:0] lut186=64'h10090a004000a604;
wire [5:0] key186={(raw[45]^raw[41]),(!(raw[25]^raw[40])),((raw[12]^raw[18])|raw[14]),(raw[12]^raw[18]),(!raw[30]&raw[1]),(!(raw[5]^raw[26]))};
wire [63:0] lut187=64'h0013051880116242;
wire [5:0] key187={raw[5],(!raw[47]&raw[41]),raw[45],raw[12],(!(raw[28]^raw[46])),(raw[31]|raw[8])};
wire [63:0] lut188=64'h8001006006393900;
wire [5:0] key188={(raw[3]^raw[30]),(raw[44]|raw[34]),raw[37],raw[3],(raw[1]&!raw[30]),(!raw[10]|raw[25])};
wire [63:0] lut189=64'h060601f602150000;
wire [5:0] key189={((raw[47]^raw[28])^raw[34]),raw[20],(raw[27]|raw[4]),(raw[47]^raw[28]),(raw[39]&!raw[46]),raw[31]};
wire [63:0] lut190=64'h01c954a000050620;
wire [5:0] key190={raw[3],(raw[45]^raw[30]),(!(raw[33]^raw[43])),(raw[26]|!raw[7]),(raw[41]|raw[39]),raw[8]};
wire [63:0] lut191=64'h002a000900002210;
wire [5:0] key191={(raw[40]|!raw[4]),raw[39],(!raw[0]&raw[17]),(!(raw[14]^(!raw[44]&raw[8]))),(!raw[44]&raw[8]),(!(raw[43]^raw[45]))};
wire [63:0] lut192=64'hc000a413040a0009;
wire [5:0] key192={(!(raw[22]^raw[42])),(raw[11]^raw[26]),raw[4],raw[43],(!(raw[12]^(raw[43]|raw[36]))),raw[8]};
wire [63:0] lut193=64'h8601c9108e009210;
wire [5:0] key193={(!(raw[0]^raw[29])),raw[8],(!(raw[38]^raw[40])),(raw[4]|raw[2]),(raw[37]|raw[34]),(!(raw[2]^raw[5]))};
wire [63:0] lut194=64'h490860340206013c;
wire [5:0] key194={(!(raw[39]^raw[20])),(!raw[34]|raw[20]),(raw[32]|raw[7]),(raw[36]|raw[20]),raw[33],(!raw[42]&raw[4])};
wire [63:0] lut195=64'h4804481918040818;
wire [5:0] key195={(!raw[14]|raw[45]),(!(raw[45]^raw[15])),(raw[18]&raw[44]),(raw[43]&raw[8]),(raw[41]|!raw[3]),(raw[25]^raw[46])};
wire [63:0] lut196=64'h0800080004004300;
wire [5:0] key196={raw[46],raw[10],(!(raw[30]&raw[23])),(raw[37]&!raw[5]),(!(raw[16]&raw[43])),(raw[10]^raw[6])};
wire [63:0] lut197=64'h0860500500265804;
wire [5:0] key197={(raw[31]|!raw[5]),(raw[42]|!raw[33]),(raw[36]&!raw[23]),(!(raw[22]|raw[37])&raw[10]),raw[19],(!(raw[27]^raw[34]))};
wire [63:0] lut198=64'h4400989a10100888;
wire [5:0] key198={(!raw[27]&raw[37]),raw[34],raw[0],(raw[21]^raw[8]),raw[3],(raw[33]&raw[13])};
wire [63:0] lut199=64'ha14504c250101b80;
wire [5:0] key199={(!raw[17]|raw[37]),raw[18],(!(raw[5]^raw[43])),((raw[14]|!raw[43])&!(!raw[5]&raw[16])),(raw[8]|raw[24]),(!raw[45]&raw[2])};
wire [63:0] lut200=64'h44d010a020893206;
wire [5:0] key200={(raw[26]|raw[41]),raw[1],(raw[42]^raw[37]),raw[7],(!(raw[32]^raw[12])),(raw[47]|raw[25])};
wire [63:0] lut201=64'h0001080424408020;
wire [5:0] key201={raw[3],(!((!raw[1]|raw[2])^raw[46])),(raw[17]&raw[16]),raw[14],(!raw[1]|raw[2]),(raw[40]|(raw[32]&!raw[2]))};
wire [63:0] lut202=64'h0000002033148900;
wire [5:0] key202={((raw[34]|raw[21])^raw[32]),(!raw[3]&raw[43]),raw[15],raw[10],(!(raw[14]^raw[25])),(raw[0]&!raw[1])};
wire [63:0] lut203=64'h10e10db8c01c0618;
wire [5:0] key203={raw[43],raw[41],(raw[1]&!raw[38]),(raw[25]|raw[5]),(raw[24]^raw[40]),raw[2]};
wire [63:0] lut204=64'h03910810c0000c34;
wire [5:0] key204={(raw[46]|raw[15]),(raw[31]^raw[8]),raw[31],raw[34],(!raw[33]|raw[45]),raw[2]};
wire [63:0] lut205=64'h0033330040200011;
wire [5:0] key205={(raw[5]&!raw[34]),(raw[45]|raw[8]),(!(raw[21]^raw[22])),(!(raw[12]^raw[3])),raw[46],(raw[21]|raw[23])};
wire [63:0] lut206=64'h800038180c0a1480;
wire [5:0] key206={raw[33],raw[5],(raw[41]^raw[7]),(raw[34]^raw[4]),(raw[22]^raw[37]),raw[8]};
wire [63:0] lut207=64'h1800288121900086;
wire [5:0] key207={raw[13],raw[12],(!raw[4]&raw[1]),(raw[18]|raw[26]),(raw[14]|raw[43]),(raw[30]^raw[14])};
wire [63:0] lut208=64'h900120280a00c120;
wire [5:0] key208={raw[2],(raw[27]|raw[3]),raw[33],raw[37],((raw[45]|raw[28])^raw[36]),(!raw[34]&raw[11])};
wire [63:0] lut209=64'h0040020600104a40;
wire [5:0] key209={(raw[5]|raw[27]),raw[31],(raw[22]|raw[37]),(!(raw[46]^raw[4])),raw[1],(raw[4]&!raw[34])};
wire [63:0] lut210=64'hd0180104040a4051;
wire [5:0] key210={(!(raw[21]^raw[37])),(raw[9]&!raw[34]),(!raw[28]&raw[39]),raw[17],raw[8],raw[21]};
wire [63:0] lut211=64'h000604400048c002;
wire [5:0] key211={raw[10],raw[30],(!raw[20]&raw[43]),(!raw[40]&raw[2]),(raw[24]|raw[43]),(raw[16]&!raw[46])};
wire [63:0] lut212=64'h9470800002082c94;
wire [5:0] key212={(!(raw[37]^raw[46])),(raw[1]|raw[14]),(!(raw[13]^raw[44])),(!raw[4]|raw[3]),(raw[26]|!raw[5]),raw[13]};
wire [63:0] lut213=64'h00114040c1230060;
wire [5:0] key213={raw[13],(!(raw[37]^raw[25])),(raw[42]^raw[39]),(!(raw[47]^raw[29])),(raw[43]|raw[22]),(raw[12]&(raw[36]^raw[41]))};
wire [63:0] lut214=64'h000000800220b008;
wire [5:0] key214={(!raw[35]&raw[24]),raw[3],raw[5],(!(raw[33]&raw[8])),raw[4],(!(raw[8]&raw[37]))};
wire [63:0] lut215=64'h0100010000029841;
wire [5:0] key215={raw[22],raw[11],(raw[43]^raw[21]),(raw[14]&raw[3]),(raw[42]^(raw[43]^raw[2])),(raw[43]^raw[2])};
wire [63:0] lut216=64'h142c41c1a22a0222;
wire [5:0] key216={raw[8],raw[13],(!(raw[7]^raw[29])),(raw[34]|raw[40]),(!(raw[30]^raw[9])),(!(raw[33]^raw[43]))};
wire [63:0] lut217=64'h2980382191615b00;
wire [5:0] key217={((raw[31]|raw[7])^raw[5]),(raw[16]&!raw[39]),(raw[3]&!raw[42]),(!(raw[22]^raw[41])),(raw[31]|raw[7]),(!(raw[43]^raw[39]))};
wire [63:0] lut218=64'h00900071a0059003;
wire [5:0] key218={(!raw[21]&raw[44]),raw[9],raw[36],(raw[47]|(raw[30]^raw[37])),(raw[8]&(!(raw[23]&raw[6]))),(raw[46]|raw[14])};
wire [63:0] lut219=64'h2c0c441ec0862c9b;
wire [5:0] key219={(!raw[35]&raw[7]),(raw[39]|raw[44]),raw[17],(raw[27]^raw[10]),(!(raw[30]^raw[7])),raw[3]};
wire [63:0] lut220=64'h4124231021080031;
wire [5:0] key220={(raw[8]|raw[47]),((raw[7]|raw[43])|raw[24]),(raw[34]|!raw[10]),(!(raw[32]^raw[19])),(raw[7]|raw[43]),raw[20]};
wire [63:0] lut221=64'h68a30012846589c1;
wire [5:0] key221={(raw[45]^raw[34]),raw[10],raw[39],(raw[0]^raw[44]),(!(raw[36]^raw[41])),(raw[11]^raw[22])};
wire [63:0] lut222=64'h00020011001400e0;
wire [5:0] key222={raw[31],raw[34],(raw[42]&(!(raw[3]^raw[3]))),(!(raw[37]^(!(raw[3]^raw[3])))),raw[12],(!(raw[7]^raw[37]))};
wire [63:0] lut223=64'h01890400200c1005;
wire [5:0] key223={raw[11],(!raw[9]|raw[41]),(raw[47]|raw[30]),(!(raw[4]^(!(raw[44]^raw[46])))),(raw[25]^raw[24]),(!(!(raw[27]&raw[8]))|(raw[33]^raw[37]))};
wire [63:0] lut224=64'h7241002a035153c8;
wire [5:0] key224={(!(raw[33]^raw[2])),(!(raw[43]^raw[22])),(!(raw[21]^(!raw[47]&raw[8]))),raw[9],raw[40],(raw[25]|raw[1])};
wire [63:0] lut225=64'h1a4c740271b20007;
wire [5:0] key225={(raw[47]^raw[25]),raw[44],(!(raw[14]^raw[4])),raw[10],(!raw[7]|raw[27]),(raw[37]^raw[12])};
wire [63:0] lut226=64'h94932a422001002c;
wire [5:0] key226={(!raw[25]|raw[32]),(raw[37]|raw[34]),(!raw[1]|raw[47]),(!raw[15]|raw[20]),raw[10],raw[17]};
wire [63:0] lut227=64'h0220000400410324;
wire [5:0] key227={raw[30],(raw[9]^raw[34]),(!raw[22]&raw[37]),raw[31],(raw[25]|raw[38]),(!(raw[9]^raw[30]))};
wire [63:0] lut228=64'h0444014001804080;
wire [5:0] key228={(raw[22]^raw[28]),(raw[25]|raw[0]),(!(raw[4]^raw[2])),(raw[18]|raw[24]),(raw[35]|!raw[34]),(raw[27]|raw[35])};
wire [63:0] lut229=64'h03f00404501030b2;
wire [5:0] key229={(!raw[46]|(raw[37]|raw[16])),(raw[4]&!raw[27]),raw[2],(!raw[41]|raw[29]),(raw[7]^raw[29]),(!(raw[10]^raw[1]))};
wire [63:0] lut230=64'h441150108000a5a1;
wire [5:0] key230={(raw[24]^raw[23]),(raw[14]|(raw[37]|raw[18])),(!(raw[1]^(raw[10]&!raw[23]))),(!(raw[28]^raw[17])),(raw[10]&!raw[23]),raw[22]};
wire [63:0] lut231=64'h0024b002c030fe0d;
wire [5:0] key231={(!raw[8]|raw[44]),raw[5],raw[34],(!(raw[31]^raw[3])),raw[9],(!raw[31]&raw[10])};
wire [63:0] lut232=64'h2090019220000082;
wire [5:0] key232={((raw[46]&!raw[5])^raw[20]),(!raw[1]|raw[33]),(raw[31]|raw[19]),(raw[45]^raw[22]),raw[10],(raw[30]^raw[0])};
wire [63:0] lut233=64'h8800100180011510;
wire [5:0] key233={(!(raw[13]^raw[4])),(raw[34]|raw[42]),(!(raw[12]&raw[43])),raw[4],raw[5],raw[34]};
wire signed [23:0] adjust=(lut0[key0]?(-16384):0) +
(lut1[key1]?(-16384):0) +
(lut2[key2]?(-4096):0) +
(lut3[key3]?(2048):0) +
(lut4[key4]?(-4096):0) +
(lut5[key5]?(1024):0) +
(lut6[key6]?(-1024):0) +
(lut7[key7]?(-1024):0) +
(lut8[key8]?(4096):0) +
(lut9[key9]?(1024):0) +
(lut10[key10]?(2048):0) +
(lut11[key11]?(2048):0) +
(lut12[key12]?(1024):0) +
(lut13[key13]?(-512):0) +
(lut14[key14]?(-4096):0) +
(lut15[key15]?(-1024):0) +
(lut16[key16]?(-2048):0) +
(lut17[key17]?(512):0) +
(lut18[key18]?(-512):0) +
(lut19[key19]?(-1024):0) +
(lut20[key20]?(512):0) +
(lut21[key21]?(2048):0) +
(lut22[key22]?(-1024):0) +
(lut23[key23]?(512):0) +
(lut24[key24]?(512):0) +
(lut25[key25]?(1024):0) +
(lut26[key26]?(2048):0) +
(lut27[key27]?(512):0) +
(lut28[key28]?(2048):0) +
(lut29[key29]?(2048):0) +
(lut30[key30]?(1024):0) +
(lut31[key31]?(-1024):0) +
(lut32[key32]?(512):0) +
(lut33[key33]?(512):0) +
(lut34[key34]?(512):0) +
(lut35[key35]?(512):0) +
(lut36[key36]?(-512):0) +
(lut37[key37]?(-512):0) +
(lut38[key38]?(-512):0) +
(lut39[key39]?(-1024):0) +
(lut40[key40]?(512):0) +
(lut41[key41]?(512):0) +
(lut42[key42]?(-512):0) +
(lut43[key43]?(1024):0) +
(lut44[key44]?(512):0) +
(lut45[key45]?(512):0) +
(lut46[key46]?(-512):0) +
(lut47[key47]?(256):0) +
(lut48[key48]?(256):0) +
(lut49[key49]?(-1024):0) +
(lut50[key50]?(512):0) +
(lut51[key51]?(-256):0) +
(lut52[key52]?(256):0) +
(lut53[key53]?(-512):0) +
(lut54[key54]?(-512):0) +
(lut55[key55]?(-1024):0) +
(lut56[key56]?(-512):0) +
(lut57[key57]?(-1024):0) +
(lut58[key58]?(1024):0) +
(lut59[key59]?(-256):0) +
(lut60[key60]?(512):0) +
(lut61[key61]?(512):0) +
(lut62[key62]?(-512):0) +
(lut63[key63]?(-512):0) +
(lut64[key64]?(1024):0) +
(lut65[key65]?(-512):0) +
(lut66[key66]?(512):0) +
(lut67[key67]?(256):0) +
(lut68[key68]?(-256):0) +
(lut69[key69]?(-512):0) +
(lut70[key70]?(256):0) +
(lut71[key71]?(-256):0) +
(lut72[key72]?(512):0) +
(lut73[key73]?(-256):0) +
(lut74[key74]?(512):0) +
(lut75[key75]?(256):0) +
(lut76[key76]?(-256):0) +
(lut77[key77]?(-512):0) +
(lut78[key78]?(-512):0) +
(lut79[key79]?(512):0) +
(lut80[key80]?(256):0) +
(lut81[key81]?(-512):0) +
(lut82[key82]?(-256):0) +
(lut83[key83]?(256):0) +
(lut84[key84]?(1024):0) +
(lut85[key85]?(-512):0) +
(lut86[key86]?(256):0) +
(lut87[key87]?(-256):0) +
(lut88[key88]?(512):0) +
(lut89[key89]?(-256):0) +
(lut90[key90]?(-256):0) +
(lut91[key91]?(256):0) +
(lut92[key92]?(-512):0) +
(lut93[key93]?(256):0) +
(lut94[key94]?(-256):0) +
(lut95[key95]?(-256):0) +
(lut96[key96]?(256):0) +
(lut97[key97]?(-256):0) +
(lut98[key98]?(-256):0) +
(lut99[key99]?(-256):0) +
(lut100[key100]?(-256):0) +
(lut101[key101]?(512):0) +
(lut102[key102]?(512):0) +
(lut103[key103]?(-512):0) +
(lut104[key104]?(-256):0) +
(lut105[key105]?(-256):0) +
(lut106[key106]?(-256):0) +
(lut107[key107]?(1024):0) +
(lut108[key108]?(-256):0) +
(lut109[key109]?(-2048):0) +
(lut110[key110]?(-256):0) +
(lut111[key111]?(256):0) +
(lut112[key112]?(256):0) +
(lut113[key113]?(-256):0) +
(lut114[key114]?(-256):0) +
(lut115[key115]?(256):0) +
(lut116[key116]?(256):0) +
(lut117[key117]?(-256):0) +
(lut118[key118]?(128):0) +
(lut119[key119]?(-256):0) +
(lut120[key120]?(-512):0) +
(lut121[key121]?(512):0) +
(lut122[key122]?(-256):0) +
(lut123[key123]?(256):0) +
(lut124[key124]?(256):0) +
(lut125[key125]?(-256):0) +
(lut126[key126]?(-256):0) +
(lut127[key127]?(256):0) +
(lut128[key128]?(-512):0) +
(lut129[key129]?(256):0) +
(lut130[key130]?(256):0) +
(lut131[key131]?(-256):0) +
(lut132[key132]?(-256):0) +
(lut133[key133]?(256):0) +
(lut134[key134]?(256):0) +
(lut135[key135]?(-256):0) +
(lut136[key136]?(256):0) +
(lut137[key137]?(-512):0) +
(lut138[key138]?(256):0) +
(lut139[key139]?(256):0) +
(lut140[key140]?(256):0) +
(lut141[key141]?(-512):0) +
(lut142[key142]?(256):0) +
(lut143[key143]?(256):0) +
(lut144[key144]?(-256):0) +
(lut145[key145]?(512):0) +
(lut146[key146]?(256):0) +
(lut147[key147]?(-512):0) +
(lut148[key148]?(128):0) +
(lut149[key149]?(-256):0) +
(lut150[key150]?(-256):0) +
(lut151[key151]?(-256):0) +
(lut152[key152]?(-1024):0) +
(lut153[key153]?(-512):0) +
(lut154[key154]?(-512):0) +
(lut155[key155]?(-512):0) +
(lut156[key156]?(512):0) +
(lut157[key157]?(256):0) +
(lut158[key158]?(-512):0) +
(lut159[key159]?(-256):0) +
(lut160[key160]?(256):0) +
(lut161[key161]?(256):0) +
(lut162[key162]?(-512):0) +
(lut163[key163]?(-512):0) +
(lut164[key164]?(256):0) +
(lut165[key165]?(-512):0) +
(lut166[key166]?(256):0) +
(lut167[key167]?(256):0) +
(lut168[key168]?(256):0) +
(lut169[key169]?(-512):0) +
(lut170[key170]?(-256):0) +
(lut171[key171]?(256):0) +
(lut172[key172]?(-256):0) +
(lut173[key173]?(-256):0) +
(lut174[key174]?(256):0) +
(lut175[key175]?(256):0) +
(lut176[key176]?(-256):0) +
(lut177[key177]?(-512):0) +
(lut178[key178]?(512):0) +
(lut179[key179]?(-512):0) +
(lut180[key180]?(256):0) +
(lut181[key181]?(-256):0) +
(lut182[key182]?(256):0) +
(lut183[key183]?(256):0) +
(lut184[key184]?(-512):0) +
(lut185[key185]?(256):0) +
(lut186[key186]?(256):0) +
(lut187[key187]?(-256):0) +
(lut188[key188]?(-256):0) +
(lut189[key189]?(256):0) +
(lut190[key190]?(-256):0) +
(lut191[key191]?(-256):0) +
(lut192[key192]?(-256):0) +
(lut193[key193]?(-256):0) +
(lut194[key194]?(-256):0) +
(lut195[key195]?(-256):0) +
(lut196[key196]?(-256):0) +
(lut197[key197]?(-256):0) +
(lut198[key198]?(256):0) +
(lut199[key199]?(-256):0) +
(lut200[key200]?(256):0) +
(lut201[key201]?(-512):0) +
(lut202[key202]?(-256):0) +
(lut203[key203]?(256):0) +
(lut204[key204]?(-256):0) +
(lut205[key205]?(256):0) +
(lut206[key206]?(-256):0) +
(lut207[key207]?(-256):0) +
(lut208[key208]?(256):0) +
(lut209[key209]?(256):0) +
(lut210[key210]?(256):0) +
(lut211[key211]?(-256):0) +
(lut212[key212]?(256):0) +
(lut213[key213]?(-256):0) +
(lut214[key214]?(-256):0) +
(lut215[key215]?(-256):0) +
(lut216[key216]?(128):0) +
(lut217[key217]?(256):0) +
(lut218[key218]?(-256):0) +
(lut219[key219]?(128):0) +
(lut220[key220]?(-256):0) +
(lut221[key221]?(128):0) +
(lut222[key222]?(-512):0) +
(lut223[key223]?(256):0) +
(lut224[key224]?(128):0) +
(lut225[key225]?(-256):0) +
(lut226[key226]?(256):0) +
(lut227[key227]?(-256):0) +
(lut228[key228]?(256):0) +
(lut229[key229]?(256):0) +
(lut230[key230]?(-256):0) +
(lut231[key231]?(-256):0) +
(lut232[key232]?(256):0) +
(lut233[key233]?(-256):0);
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
always @* prior=sc*1024+adjust;
endmodule
module control(input clk,rst,start,input [14:0] m,input [1:0] rolls,
 input ready,input signed [23:0] value,input signed [23:0] prior,input [21:0] rankkey,
 output reg [5:0] action,choice,output reg signed [23:0] winner,output reg done,
 output reg [2:0] phase,output go);
 reg [1:0] state;
 reg [21:0] tiekey;
 wire signed [23:0] score=value+prior;
 assign go=state==1&&phase==6;
 always @(posedge clk)begin
 done<=0;
 if(rst)state<=0;
 else case(state)
 0:if(start)begin
 action<=rolls==0?32:0;state<=1;phase<=0;winner<=-8000000;tiekey<=0;
 end
 1:if(action[5]&&!m[action[3:0]])state<=3;
   else state<=2;
   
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

