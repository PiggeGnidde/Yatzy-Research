from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
s=s.replace('module encoder(', 'module encoder(output [95:0] signals,')
s=s.replace('always @* prior=', '''assign signals={
 r<=30,r<=18,r<=12,r<7,!(|m[5:0]),n!=0&&s>=5*n,s>=4*n,k==2&&l==2,
 n==k+l,wr&&sc==0,rolls==0,wr&&c<6,mar>6,mar< -4,mar<0,r>5*ww,
 r==0,rows<=11,rows<=8,rows<=5,rows<=3, f!=0&&m[f-1],tot>=9,hits>=3,
 hits==1,hits==0,s>=20,s>=16,s>=12,g>=4,f==6,f==5,
 f==4,f==3,f==2,f==1,l==2,l==1,k==n,k==4,
 k==3,k==2,k==1,n==4,n==3,n==2,n==1,n==0,
 raw[47:40],first,u[6][2:0],u[5][2:0],u[4][2:0],u[3][2:0],u[2][2:0],u[1][2:0],raw[20:0]};
always @* prior=''')
s=s.replace('module chip(input clk','module chip(input residual,input clk').replace(' encoder enc(.*);',''' wire [95:0] signals;
 wire signed [14:0] delta;
 forest rf(clk,rst,go,signals,delta);
 wire signed [23:0] fixed_value=value+(residual?{{9{delta[14]}},delta}:24'd0);
 encoder enc(.*);''').replace('control ctl(.winner','control ctl(.value(fixed_value),.winner')
Path('core.sv').write_text(s)
s=Path(sys.argv[2]).read_text().split('module top')[0]
s=s.replace('output reg use_result','output reg [9:0] best,output reg use_result').replace('reg [8:0] best;','').replace('[8:0] candidate={pts[row],2','[9:0] candidate={pts[row],3').replace('offset.hex','cont.hex')
Path('terminal.sv').write_text(s)
