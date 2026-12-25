from encode import encoder
def generate(serial):
 s=encoder().replace('module encoder(', 'module encoder(input clk,input [2:0] phase,')
 if not serial:return s
 s=s.replace('integer u[0:6]', '''reg signed [15:0] sa,sb,ta,tb;
 integer pick,deltaA,deltaB,inv;
 always @(posedge clk) if(phase<6)begin
 sa <= (phase==0?0:sa)+deltaA;
 sb <= (phase==0?0:sb)+deltaB;
 if(phase==0||pick==f)begin ta<=pick==f?deltaA:0;tb<=pick==f?deltaB:0;end
 end
 integer u[0:6]''')
 s=s.replace(' rankkey={1\'b0', ''' pick=phase<6?phase+1:1;
 inv=scale[pick];
 deltaA=u[pick]&&m[pick-1]?norm(mar+2*(u[pick]-1)*pick,inv)-h:0;
 deltaB=u[pick]&&m[pick-1]?norm(mar+2*(u[pick]-2)*pick,inv)-h:0;
 x[58]=sa;x[61]=sb;
 rankkey={1'b0''').replace('openface?b[f]','openface?tb').replace('openface?a[f]','openface?ta')
 if serial==2:
  s=s.replace("input integer arg,scale","input signed [8:0] arg,input signed [14:0] scale").replace("integer u[0:6],x[0:63],a[0:6],b[0:6],scale[0:6];","reg signed [3:0] u[0:6]; reg signed [15:0] x[0:63],a[0:6],b[0:6],scale[0:6];").replace("integer i,j,n,k,l,f,g,s,hits,tot,mult,twos,delta,y,ff,ww,mar,h,r,c,p,q,tr,quad,sc,base,sm,lc,live,rows,hit,dead;","reg signed [3:0] n,k,l,f,g,y,p,q,tr,quad;reg signed [6:0] s,hits,tot,ww,r,rows;integer i,j,mult,twos,delta,ff,mar,h,c,sc,base,sm,lc,live,hit,dead;")
 return s
if __name__=='__main__':
 import sys
 print(generate(int(sys.argv[1])))
