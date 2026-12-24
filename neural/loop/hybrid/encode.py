from math import sqrt
def table(name,values,bits=16):
    return f'function automatic signed [{bits-1}:0] {name}(input integer a); begin case(a)\n'+''.join(f'{i}:{name}={v};\n' for i,v in enumerate(values))+f'default:{name}=0; endcase end endfunction\n'

def encoder():
    sums=[sum(i*i for i in range(1,7) if m>>(i-1)&1) for m in range(64)]
    return '''module encoder(input [14:0] dice,m,input [6:0] upper,input [1:0] rolls,input [5:0] action,input [5:0] index,
output reg signed [15:0] feature,output reg signed [17:0] prior,output reg [21:0] rankkey);
''' + table('recip',[round(4096/sqrt(x+.25)) for x in sums])+table('root',[round(128*sqrt(x)) for x in sums])+table('divn',[0]+[round(1024/i) for i in range(1,16)])+table('tenth',[round(i*102.4) for i in range(31)])+table('fifth',[round(i*204.8) for i in range(25)])+table('over36',[round(i*1024/36) for i in range(145)])+'''
function automatic signed [15:0] norm(input integer arg,scale);
 integer a; begin a=(arg*scale+4)>>>3;norm=a>2048?2048:a< -2048?-2048:a;end
endfunction
integer u[0:6],x[0:63],a[0:6],b[0:6],scale[0:6];
integer i,j,n,k,l,f,g,s,hits,tot,mult,twos,delta,y,ff,ww,mar,h,r,c,p,q,tr,quad,sc,base,sm,lc,live,rows,hit,dead;
reg wr,first,solo,mono,openface;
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
  x[44]=openface?b[f]:0;x[45]=solo?delta:0;x[46]=m[13]&&first?delta:0;
  x[47]=m[14]&&k>=2&&mono&&first?(k==2?1024:2048):0;
  x[48]=m[7]&&k<=2&&l==1?(f+g-7)*1024:0;x[49]=m[7]&&k==2?(f-3)*1024:0;
  x[50]=m[12]&&n==k+l&&k<=3?(k+l-2)*1024:0;
  x[51]=(solo&&n>=2&&!u[6]&&m[10]&&first)*1024;x[52]=(solo&&n>=2&&!u[1]&&m[11]&&first)*1024;
  x[53]=m[7]&&k+l==n&&l==1?(f+g-7)*1024:0;
  x[54]=(mono&&openface)*1024;x[55]=first?x[54]:0;x[56]=n==0?1024:0;
  x[57]=lc*16;x[62]=over36(sm);x[63]=mono&&openface?a[f]:0;
 end
 prior=sc*1024-base;
 feature=x[index];
end
endmodule
'''
if __name__=='__main__':print(encoder())
