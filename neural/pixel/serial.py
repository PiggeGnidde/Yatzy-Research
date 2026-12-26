import sys,numpy as np
from pathlib import Path
src=Path(sys.argv[1])
H,K,n,*w=map(int,src.read_text().split())
w=np.array(w);a=52*H;b=a+K*H
assert len(w)==b+K
w=np.r_[w[:a].reshape(52,H).T.ravel(),w[a:b].reshape(H,K).T.ravel(),w[b:]]
assert abs(w[:b]).max()<=2**(n-1) and w[:b].max()<=2**(n-1)
assert abs(w[b:]).max()<256
Path('weights.hex').write_text(''.join(f'{abs(v)+256*int(v<0):03x}\n' for v in w))
s=Path('dS/chip.sv').read_text()
i=s.index('reg [13:0] pc;');j=s.index('integer cnt',i)
s=s[:i]+f'''localparam AEND={a},BEND={b},WEIGHT_BITS={n},WIDTH={H},HEIGHT={K};
reg [11:0] pc;
reg [5:0] srcid,dst;
reg [3:0] digit;
reg signed [23:0] mac,outsum;
reg [11:0] vec1[0:WIDTH-1],tmpact;
reg stream;
reg [8:0] rom[0:BEND+HEIGHT-1];
initial $readmemh("weights.hex",rom);
wire [8:0] coef=rom[stream?BEND+dst:pc];
''' +s[j:]
i=s.index(' if(srcid<15)');j=s.index('always @(posedge clk)',i)
s=s[:i]+''' if(srcid<15)qf=m[srcid]*128;
 else if(srcid<30)qf=(srcid==15+row)?128:0;
 else if(srcid<36)qf=(srcid==30+cc)?128:0;
 else case(srcid)
 36:qf=nr*2;37:qf=avail*8;38:qf=dd*16;
 39:qf=gg*2;40:qf=ll*8;41:qf=(gg-3*ll)*16;
 42:qf=(gg<=0)?128:0;43:qf=(gg>5*ll)?128:0;44:qf=(nr==0)?128:0;
 45:qf=(nr>5*avail)?128:0;46:qf=cnt*8;
 47:qf=clip5(gg-3*ll)*32;48:qf=clip5(dd)*32;
 49:qf=clip6(gg-5*ll)*16;50:qf=clip6(nr-5*avail)*16;
 default:qf=128;endcase
end
wire signed [23:0] operand=pc<AEND?$signed(qf):$signed({1'b0,(stream?tmpact:vec1[srcid])});
wire finalbit=digit==(stream?8:WEIGHT_BITS-1);
wire [23:0] add_nn=(digit!=8&&coef[digit])?(operand<<<digit):0;
wire signed [23:0] nxt=shared_sum;
wire signed [23:0] rnd=(nxt+(24'sd1<<<(WEIGHT_BITS-3)))>>>(WEIGHT_BITS-2);
wire [11:0] act=rnd<0?0:rnd>4095?4095:rnd[11:0];
wire signed [31:0] pred=((3*nxt+32'sd128)>>>8)+1024+16*sc;
wire [10:0] nv=pred<0?0:pred>2047?2047:pred[10:0];
always @(posedge clk)'''.replace('always @(posedge clk)','')+s[j:]
i=s.index('wire [23:0] shared_sum=');j=s.index('\n',i)
s=s[:i]+'''wire [23:0] shared_sum;
''' +s[j:]
i=s.index('wire signed [23:0] nxt')
s=s[:i]+'''wire [23:0] lhs=i==93?mac:i==89?acc:{{4{base[19]}},base};
wire [23:0] rhs=i==93?add_nn:i==89?{13'd0,peak}:{{4{term[19]}},term};
wire neg=i==93?coef[8]:i!=89&&token[4];
assign shared_sum=lhs+(neg? -rhs:rhs);
''' +s[i:]
s=s.replace('i<=93;stream<=0;', 'i<=93;digit<=0;stream<=0;')
i=s.index('if(stream&&dst==63)');j=s.index(' end else if(i==85)',i)
s=s[:i]+'''if(!finalbit)begin digit<=digit+1;mac<=nxt;end
 else begin
 digit<=0;
 if(stream&&dst==HEIGHT-1)begin
 if(inner)begin if(nv>peak)peak<=nv;i<=84;end
 else begin sum<=$signed({1'b0,nv,5'b0})-20'sd32768;i<=87;end
 end else if(stream)begin
 stream<=0;outsum<=nxt;dst<=dst+1;mac<=0;
 end else begin
 pc<=pc+1;
 if((pc<AEND&&srcid==51)||(pc>=AEND&&srcid==WIDTH-1))begin
 if(pc<AEND)begin vec1[dst]<=act;mac<=0;dst<=pc==AEND-1?0:dst+1;end
 else begin tmpact<=act;stream<=1;mac<=outsum;end
 srcid<=0;
 end else begin srcid<=srcid+1;mac<=nxt;end end end
''' +s[j:]
print(s)
