def aug(s):
 s=s.replace('wire [47:0] raw=', '''function automatic signed [7:0] bonus(input signed [7:0] t,need);
 integer v;begin
 v=25+3*(3*t-need);
 bonus=need<=0?50:need>5*t?0:v<0?0:v>50?50:v;
 end endfunction
 wire top=wr&&c<6;
 wire [2:0] face=wr?(top?ff:0):f;
 wire [2:0] count=wr?(top?u[ff]:0):k;
 wire [2:0] second=wr?0:l;
 wire [2:0] total=wr?count:n;
 wire [15:0] extra={top,3*ww>=r,r>0&&r<=count*face,r>0&&r<=5*ww,
 count+second==total,total>=3,count<=1,count==total,face!=0&&m[face-1],
 second>=2,count>=4,count>=3,count>=2,face};
 wire [47:0] low=''').replace('wire [','wire [')
 s=s.replace('reg [','reg [',1).replace(' rbits;',' rbits;\nwire [63:0] raw={extra,low};',1)
 return s.replace('prior=sc*1024+adjust;', 'prior=sc*1024-base+adjust+(top?1024*(bonus(ww-ff,r-sc)-bonus(ww,r)):0);')
