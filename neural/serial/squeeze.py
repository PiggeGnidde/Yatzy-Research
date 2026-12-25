def squeeze(s,flags):
 # For four kept dice only one die differs. Sum has exactly the order of the multiset.
 s=s.replace('[21:0] rankkey','[13:0] rankkey').replace('[21:0] tiekey','[13:0] tiekey')
 s=s.replace("rankkey={1'b0,n[2:0],u[6][2:0],u[5][2:0],u[4][2:0],u[3][2:0],u[2][2:0],u[1][2:0]};","rankkey={1'b0,n[2:0],(n==4?{5'd0,s[4:0]}:{u[6][1:0],u[5][1:0],u[4][1:0],u[3][1:0],u[2][1:0]})};").replace("1'b1,17'd0","1'b1,9'd0")
 # The l1 norm of the last layer times the clipping limit bounds the winner.
 s=s.replace('reg signed [23:0] winner','reg signed [20:0] winner',1).replace("winner<=-8000000","winner<=-1000000")
 s=s.replace('wire signed [23:0] score','wire signed [20:0] score').replace('control ctl(.*);', 'wire signed [20:0] result21;assign winner=result21;control ctl(.winner(result21),.*);')
 # Remove unused result sign bits at feature multiplexer, quantize before selecting.
 if flags&2:
  s=s.replace(' feature=x[index];',''' for(i=0;i<64;i=i+1)x[i]=((x[i]+16)>>>5)<<<5;
 feature=x[index];''')
 # Accumulate quadratic and linear moments during the existing scan.
 if flags&4:
  table=''
  for f in range(1,7):
   for j in range(1,6):table+=f"{f*8+j}:mom={{10'd{(f*j)**2},8'd{f*f*j},5'd{f*j}}};\n"
  s=s.replace('reg signed [15:0] sa,sb,ta,tb,hh,writeNorm;', '''reg signed [15:0] sa,sb,ta,tb,hh,writeNorm;
 reg [9:0] sq;
 reg [7:0] lin;
 reg [4:0] wt;
 reg [2:0] cnt;
 reg [2:0] reached;reg two;
 reg [22:0] mom;
 always @* begin case({pick[2:0],u[pick][2:0]})
 '''+table+'''default:mom=0;endcase end
 always @(posedge clk)begin
 if(phase==0)begin sq<=0;lin<=0;wt<=0;cnt<=0;two<=0;reached<=0;end
 else if(phase<=12&&phase[0]&&m[pick-1])begin
 sq<=sq+mom[22:13];lin<=lin+mom[12:5];wt<=wt+mom[4:0];cnt<=cnt+u[pick];
 two<=two||u[pick]>=2;reached<=reached+(r>0&&mom[4:0]>=r);
 end end''')
  s=s.replace(' x[58]=sa;x[61]=sb;', ''' x[58]=sa;x[61]=sb;lc=sq;sm=lin;hits=cnt;tot=wt;
 x[60]=reached*1024;''')
  # x59 is a count, not a flag. Keep the parallel count.
 if flags&8:
  # Narrow all stored normalization terms. Values are multiples of two.
  s=s.replace('reg signed [15:0] sa,sb,ta,tb,hh,writeNorm;', 'reg signed [14:0] sa,sb;reg signed [13:0] ta,tb;reg signed [12:0] hh,writeNorm;')
  s=s.replace('reg signed [15:0] diff,newval;', 'reg signed [13:0] diff;reg signed [12:0] newval;')
 if flags&16:
  s=s.replace("x[60]=reached*1024;","x[60]=0;").replace("x[60]=x[60]+(y*i>=r&&r>0)*1024;","x[60]=0;")
 return s
