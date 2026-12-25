def cache(s):
 s=s.replace('reg signed [W-1:0] tmp;', 'reg signed [W-1:0] tmp,bank[0:22];')
 s=s.replace('?$signed(inp):$signed(tmp);','?$signed(inp):layer==1?$signed(bank[0]):$signed(tmp);')
 start=s.index(' always @(posedge clk)begin\n ready<=0;')
 end=s.index('endmodule',start)
 return s[:start]+''' integer j;
 always @(posedge clk)begin
 ready<=0;
 if(rst) layer<=3;
 else if(go)begin layer<=0;index<=0;unitid<=0;outid<=0;acc<=0;subtotal<=0;finalsum<=0;end
 else case(layer)
 0:begin
 if(index==63)begin
 for(j=0;j<22;j=j+1)bank[j]<=bank[j+1];
 bank[22]<=neuron;index<=0;acc<=0;
 if(unitid==22)begin layer<=1;unitid<=0;end else unitid<=unitid+1;
 end else begin index<=index+1;acc<=total;end
 end
 1:begin
 for(j=0;j<22;j=j+1)bank[j]<=bank[j+1];
 bank[22]<=bank[0];
 if(index==22)begin tmp<=neuron;index<=outid;layer<=2;subtotal<=0;end
 else begin subtotal<=total;index<=index+1;end
 end
 2:begin
 finalsum<=total;
 if(outid==20)begin ready<=1;layer<=3;end
 else begin outid<=outid+1;index<=0;layer<=1;end
 end
 default:layer<=3;
 endcase
 end
'''+s[end:]
