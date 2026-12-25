from combine import combine
import sys
a,b=map(int,sys.argv[1:])
s=combine(0,0,5,-1)
s=s.replace('[1:0] correction','[2:0] correction').replace('assign correction=',"""wire [63:0] lut3=64'h0000000a01002000;
wire [5:0] key3={raw[34],(raw[10]&raw[36]),(raw[21]|!raw[6]),raw[37],raw[2],(!((raw[7]|raw[10])&raw[36]))};
assign correction=lut3[key3]+""")
print(s.replace('x[57]=lc*16;',f'x[58]=({a}*$signed(x[41])+{b}*$signed(x[61]))>>>2;x[57]=lc*16;'))
