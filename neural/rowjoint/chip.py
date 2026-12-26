import sys,subprocess,numpy as np
from pathlib import Path
w=np.rint(np.fromfile(sys.argv[2] if len(sys.argv)>2 else "net.bin","f")*1024).astype(int)
assert len(w)==11200 and w.min()>=-4096 and w.max()<4096
w=np.r_[w[:4992].reshape(52,96).T.ravel(),w[4992:-64].reshape(96,64).T.ravel(),w[-64:]]
Path('weights.hex').write_text(''.join(f'{v&8191:04x}\n' for v in w))
s=subprocess.check_output([sys.executable,'exact.py',sys.argv[1]],text=True)
s=s.replace('reg inner,review,pre;', 'reg inner,review,pre,again;')
s=s.replace('review<=0;pre<=0;acc','again<=0;review<=0;pre<=0;acc')
s=s.replace('begin pre<=0;outer<=31;end','begin pre<=0;review<=0;outer<=31;end')
s=s.replace('else if(wr)begin done<=1;i<=127;end',"""else if(wr)begin
 if(!use_nn&&choice[5])begin again<=1;scan<=32;best<=0;tiekey<='1;end
 else begin done<=1;i<=127;end end""")
s=s.replace('always @(posedge clk)begin','''wire use_nn=rolls==0||again||(rolls==1&&review&&!pre);
reg [13:0] pc;
reg [6:0] srcid,dst;
reg signed [39:0] mac;
reg [15:0] vec1[0:95],vec2[0:63];
reg [12:0] rom[0:11199];
initial $readmemh("weights.hex",rom);
wire signed [12:0] coef=rom[pc];
integer cnt,nr,ff,cc,dd,gg,ll,qf,ii;
function integer clip5(input integer t);
 clip5=t>5?5:t< -5?-5:t;
endfunction
function integer clip6(input integer t);
 clip6=t>6?6:t< -6?-6:t;
endfunction
always @* begin
 cnt=0;for(ii=0;ii<15;ii=ii+1)cnt=cnt+m[ii];
 nr=deficit;ff=row<6?row+1:0;cc=row<6?u[row+1]:0;dd=nr-3*avail;gg=nr-ff*cc;ll=avail-ff;
 if(srcid<15)qf=m[srcid]*1024;
 else if(srcid<30)qf=(srcid==15+row)?1024:0;
 else if(srcid<36)qf=(srcid==30+cc)?1024:0;
 else case(srcid)
 36:qf=nr*1024/63;37:qf=avail*1024/21;38:qf=dd*1024/10;
 39:qf=gg*1024/63;40:qf=ll*1024/21;41:qf=(gg-3*ll)*1024/10;
 42:qf=(gg<=0)?1024:0;43:qf=(gg>5*ll)?1024:0;44:qf=(nr==0)?1024:0;
 45:qf=(nr>5*avail)?1024:0;46:qf=cnt*1024/15;
 47:qf=clip5(gg-3*ll)*1024/5;48:qf=clip5(dd)*1024/5;
 49:qf=clip6(gg-5*ll)*1024/6;50:qf=clip6(nr-5*avail)*1024/6;
 default:qf=1024;endcase
end
wire signed [16:0] operand=pc<4992?qf[16:0]:pc<11136?{1'b0,vec1[srcid]}:{1'b0,vec2[srcid[5:0]]};
wire signed [39:0] nxt=mac+operand*coef;
wire signed [39:0] rnd=(nxt+40'sd512)>>>10;
wire [15:0] act=rnd<0?0:rnd>65535?65535:rnd[15:0];
wire signed [39:0] pred=((3*nxt+40'sd8192)>>>14)+1024+16*sc;
wire [10:0] nv=pred<0?0:pred>2047?2047:pred[10:0];
always @(posedge clk)begin''')
s=s.replace('if(wr&&!m[row])i<=84;',"""if(wr&&!m[row])i<=84;
 else if(wr&&use_nn)begin i<=93;mac<=0;srcid<=0;dst<=0;pc<=0;end""")
s=s.replace('end else if(i==85)begin','''end else if(i==93)begin
 if(pc==11199)begin
 if(inner)begin if(nv>peak)peak<=nv;i<=84;end
 else begin sum<=$signed({1'b0,nv,5'b0})-20'sd32768;i<=87;end
 end else begin
 pc<=pc+1;
 if((pc<4992&&srcid==51)||(pc>=4992&&srcid==95))begin
 if(pc<4992)vec1[dst]<=act;else vec2[dst[5:0]]<=act;
 srcid<=0;dst<=pc==4991?0:dst+1;mac<=0;
 end else begin srcid<=srcid+1;mac<=nxt;end end
 end else if(i==85)begin''')
print(s)
