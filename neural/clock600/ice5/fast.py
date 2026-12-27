from pathlib import Path
import re
s=Path('../dbit/chip.sv').read_text()
def sub(a,b,new):
 global s
 i=s.index(a);j=s.index(b,i)
 s=s[:i]+new+s[j:]
# Histogram statistics are valid well before the first strobe that uses f.
fields='k l f g n s p q tr quad'.split()
i=s.index(' n=0;k=');j=s.index(' pick=phase')
s=s[:i]+re.sub(r'\b('+'|'.join(fields)+r')\b',lambda m:'next_'+m[0],s[i:j])+s[j:]
s=s.replace('reg wr,first', ''.join('reg signed ['+('6' if v=='s' else '3')+':0] next_'+v+'; always @(posedge clk) '+v+'<=next_'+v+';\n' for v in fields)+'reg wr,first')
sub(' reg [2:0] bitpos;', ' wire neg=', ''' // Registered feature and weight, seven shift-adds modulo 2^21,
 // one activation cycle and one writeback cycle.
 reg [3:0] step;
 reg signed [20:0] term,mac;
 reg [6:0] bits;
 reg signed [11:0] act_q;
 wire signed [20:0] other=(slot!=240?(slot[3:0]==0?0:($signed(acc)<<<1)):finalsum)+(slot!=240?$signed(addend):$signed(prior));
 wire signed [20:0] total=mac;
 assign curval=other;
 always @(posedge clk)begin
   if(go) step<=0;
   else if(slot==240) begin
     step<=step==9?0:step+1;
     if(step==0)begin
       term<=minus ? -$signed({{9{src[11]}},src}) : $signed({{9{src[11]}},src});
       bits<=mag;mac<=base;
     end else if(step<=7)begin
       term<=term<<<1;bits<=bits>>1;
       if(bits[0])mac<=mac+term;
     end
   end
 end
''')
s=s.replace('assign value=total;', 'always @(posedge clk) act_q<=neuron;\n assign value=other;').replace('slot!=240)acc<=total','slot!=240)acc<=other').replace('else if(bitpos!=6||digit!=20)acc<=total;else case(layer)','else if(step==9)case(layer)').replace('tmp<=neuron','tmp<=act_q')
# Capture histogram. Phase zero only needs mar, so u is first used after ten ticks.
s=s.replace('u[0]=0;', 'hist[0]=0;').replace('u[i]=0;','hist[i]=0;').replace('u[i]=u[i]+1;', 'hist[i]=hist[i]+1;').replace('reg wr,first','''reg signed [3:0] hist[0:6];
 integer ii;
 always @(posedge clk)for(ii=0;ii<=6;ii=ii+1)u[ii]<=hist[ii];
 reg wr,first''')
s=s.replace('feature=x[index];','''end
 reg signed [15:0] features[0:63];
 integer jj;
 always @(posedge clk)for(jj=0;jj<64;jj=jj+1) features[jj]<=x[jj];
 always @* begin feature=features[index];''')
sub(' // Registered feature',' wire signed [20:0] other=', ''' // 0 settle feature bank, 1 capture source and signed coefficient,
 // 2 accumulate mod 2^21, 3 activate, 4 retire.
 reg [2:0] step;
 reg signed [11:0] source_q,act_q;
 reg signed [7:0] coefficient_q;
 reg signed [20:0] mac;
''')
sub('   if(go) step', ' wire neg=', '''   if(go) step<=0;
   else if(slot==240) begin
     step<=step==4?0:step+1;
     if(step==1)begin
       source_q<=src;
       coefficient_q<=minus ? -$signed({1'b0,mag}) : $signed({1'b0,mag});
     end
     if(step==2)mac<=base+source_q*coefficient_q;
   end
 end
''')
s=s.replace('if(step==9)case','if(step==4)case')
Path('chip.sv').write_text(s)
