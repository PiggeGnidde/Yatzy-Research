def folded(s):
 # Recompute layer 1 once per second-layer output. No bank of hidden states.
 s=s.replace('bank[0:22],tmp;', 'tmp;\n reg [4:0] outid;reg signed [26:0] subtotal;')
 s=s.replace("(layer==2?5'd0:unitid)","(layer==2?5'd0:layer==1?outid:unitid)").replace('layer==1?bank[0]:tmp','tmp')
 s=s.replace('total=acc+term','total=(layer==1?subtotal:acc)+term')
 return s.split(' integer t;')[0]+'''
 always @(posedge clk)begin
 ready<=0;
 if(rst)layer<=3;
 else if(go)begin
 layer<=0;index<=0;unitid<=0;outid<=0;acc<=0;subtotal<=0;finalsum<=0;
 end else case(layer)
 0:begin
 if(index==63)begin
 tmp<=neuron;index<=unitid;layer<=1;acc<=0;
 end else begin index<=index+1;acc<=total;end
 end
 1:begin
 if(unitid==22)begin
 tmp<=neuron;layer<=2;index<=outid;unitid<=0;subtotal<=0;
 end else begin subtotal<=total;unitid<=unitid+1;index<=0;layer<=0;end
 end
 2:begin
 if(outid==20)begin
 value<=((result<<<D)+32)>>>6;ready<=1;layer<=3;
 end else begin finalsum<=result;outid<=outid+1;index<=0;layer<=0;end
 end
 default:layer<=3;
 endcase
 end
endmodule
'''
