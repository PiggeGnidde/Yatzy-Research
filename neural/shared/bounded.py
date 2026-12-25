import sys,subprocess
s=subprocess.check_output([sys.executable,'shared.py',sys.argv[1],'5','1'],text=True)
s=s.replace('D=W+13','D=W+8').replace('reg [14:0] draw;', 'reg [14:0] draw;reg [2:0] dx,dy,dz;')
i=s.index('reg [14:0] advance;');j=s.index('wire [3:0] partial',i)
s=s[:i]+'''wire carry=dx==5&&(digits==1||(dy==5&&(digits==2||dz==5)));
function automatic [2:0] face(input [4:0] q);
begin face=q>=12?q-11:q>=6?q-5:q+1;end
endfunction
wire [14:0] rolls5={face(5'd9+dx-dy),face(5'd1+dx+dy+dz),dz+3'd1,dy+3'd1,dx+3'd1};
integer t,offset;
always @* begin
 draw=0;offset=0;
 for(t=0;t<5;t=t+1) if(!outer[t])begin
 draw[3*t+:3]=rolls5[offset+:3];offset=offset+3;
 end end
''' +s[j:]
s=s.replace("draw<={5{3'd1}};digits<=5-n","dx<=0;dy<=0;dz<=0;digits<=n==4?1:n==3?2:3")
s=s.replace('draw<=advance;', '''dx<=dx==5?0:dx+1;
 if(dx==5)begin dy<=dy==5?0:dy+1;if(dy==5)dz<=dz+1;end ''')
print(s)
