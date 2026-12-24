module tb;
reg [1375:0] x;
reg signed [31:0] prior,expected;
wire signed [31:0] value;
scorer dut(.*);
integer fd,i;
initial begin
 fd=$fopen("vectors.hex","r");
 for(i=0;i<10000;i=i+1)begin
 if($fscanf(fd,"%h %h %h",x,prior,expected)!=3)$fatal;
 #1;
 if(value!==expected)$fatal(1,"Mismatch %d %d %d",i,value,expected);
 end
 $display("PASS %d",i);
 $finish;
end
endmodule
