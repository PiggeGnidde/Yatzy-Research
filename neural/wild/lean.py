def lean(s):
 # Reuse a single physical normalization pipeline slot across every face and write.
 i=s.index('reg signed [15:0] sa')
 j=s.index('reg signed [3:0] u',i)
 s=s[:i]+'''reg signed [15:0] sa,sb,ta,tb,hh,writeNorm;
 reg signed [14:0] gain,writeGain;
 reg signed [8:0] arg;
 reg signed [15:0] diff,newval;
 integer pick;
 always @(posedge clk)begin
 if(phase==0)begin hh<=r==0?2048:!live?-2048:newval;sa<=0;sb<=0;ta<=0;tb<=0;end
 else if(phase==13)begin writeNorm<=newval;writeGain<=gain;end
 else if(phase<=12)begin
 if(phase[0])begin sa<=sa+diff;if(pick==f)ta<=diff;end
 else begin sb<=sb+diff;if(pick==f)tb<=diff;end
 end
 end
 '''+s[j:]
 s=s.replace('h=r==0?2048:!live?-2048:norm(mar,recip(m[5:0]));','h=hh;')
 i=s.index(' pick=phase');j=s.index(' x[58]=sa;',i)
 s=s[:i]+''' pick=phase==13?(c<6?c+1:1):(phase+1)>>1;
 gain=recip(phase==0?m[5:0]:(m[5:0]&~(1<<(pick-1))));
 arg=phase==0?mar:mar+2*(u[pick]-(phase==13?3:phase[0]?1:2))*pick;
 newval=norm(arg,gain);
 diff=pick>0&&pick<=6&&u[pick]&&m[pick-1]?newval-h:0;
 '''+s[j:]
 s=s.replace('norm(mar+2*(y-3)*ff,scale[ff])','writeNorm').replace('scale[ff]','writeGain')
 s=s.replace('[2:0] phase','[3:0] phase').replace('phase==6','phase==14')
 return s

def simplify(s,p):
 # Precompute the small nonlinear part, keep the tail exactly linear.
 a=s.index(' function automatic signed [31:0] act')
 b=s.index(' function automatic signed [W-1:0] quant',a)
 def func(v):
  x=abs(v)
  c=max(0,118-(x*3>>3),96-(x*3>>4),67-(x*5>>6),42-(x*7>>8),23-(x>>7),12-(x>>9),6-(x>>11),3-(x>>13))
  return (max(v,v>>4)+c+(1<<(9-p)))>>(10-p)
 # v is an exact multiple of 2^(5-p) at p<=5, switch over near-zero values.
 # Generate correction thresholds, then use an exact tail from 8192.
 def corr(x):
  return max(0,118-(x*3>>3),96-(x*3>>4),67-(x*5>>6),42-(x*7>>8),23-(x>>7),12-(x>>9),6-(x>>11),3-(x>>13))
 last=-1;ranges=[]
 for x in range(0,32769):
  y=corr(x)
  if y!=last:
   if x>0:ranges.append((x,last))
   last=y
 # Since only threshold crossings at rounding boundaries matter, use
 # a mux per output transition or short runs of constant correction.
 def chunks(sign):
  out=[];lo,hi=0,127
  for x in range(32769):
   v=sign*x
   u=func(v)*(1<<(10-p))-max(v,v>>4)-(1<<(9-p))
   l,h=max(lo,u),min(hi,u+(1<<(10-p))-1)
   if l>h:out.append((x,lo));lo,hi=max(0,u),min(127,u+(1<<(10-p))-1)
   else:lo,hi=l,h
  return ''.join(f'(x<{lim})?{c}:' for lim,c in out)+str(lo)
 act=''' function automatic signed [31:0] act(input signed [31:0] v);
 reg [31:0] x;reg signed [7:0] delta;begin
 x=v<0?-v:v;
 delta=v<0?('''+chunks(-1)+'''):('''+chunks(1)+''');
 act=(v<0?v>>>4:v)+delta;
 end endfunction
'''
 return s[:a]+act+s[b:]
