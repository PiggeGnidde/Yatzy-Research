import sys
a=open(sys.argv[1]).read().splitlines()
steps=int(a[0])
print("""module chip(input clk,start,input [14:0] m,dice,input [6:0] upper,input [1:0] rolls,output [5:0] choice,output done);
reg [127:0] statebits;
wire [5:0] r=upper>=63?0:63-upper;
wire [2:0] c[0:5];
wire [4:0] mask;
reg [5:0] phase;
wire [168:0] x={statebits,c[5],c[4],c[3],c[2],c[1],c[0],rolls,r,m};
wire [127:0] nx;""")
for i in range(6):print('assign c[%s]='%i+'+'.join(f'(dice[{j*3}+:3]=={i+1})' for j in range(5))+';')
for i,line in enumerate(a[1:129]):
 x,y,z,t=map(int,line.split())
 print(f"wire [7:0] t{i}={t};assign nx[{i}]=t{i}[{{x[{z}],x[{y}],x[{x}]}}];")
print('wire [20:0] out={'+','.join(f'x[{v}]' for v in reversed(a[129].split()))+'};')
for i in range(5):print(f'assign mask[{i}]=out[dice[{3*i}+:3]-1];')
print(f"""wire [14:0] elig=out[20:6]&m;
wire [14:0] avail=elig?elig:m;
reg [3:0] row;
integer j;
always @* begin row=0;for(j=14;j>=0;j=j-1)if(avail[j])row=j;end
assign choice=rolls!=0 && mask!=31 ? {{1'b0,mask}} : {{2'b10,row}};
assign done=phase=={steps};
always @(posedge clk) if(start)begin phase<=0;statebits<=0;end else if(!done) begin statebits<=nx;phase<=phase+1;end
endmodule""")
