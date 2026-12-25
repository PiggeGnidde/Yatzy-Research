def bias(s):
 assert 'wire [5:0] key0=' in s and 'key1=' not in s
 return (s.replace('module encoder(', 'module encoder(output correction,')
 .replace('wire signed [23:0] adjust=(lut0[key0]?(-128):0);','wire signed [23:0] adjust=0;assign correction=lut0[key0];')
 .replace('module net(input clk','module net(input correction,input clk')
 .replace('subtotal<=0;finalsum<=0;', 'subtotal<=0;finalsum<=correction?-128:0;')
 .replace('wire go,ready;','wire go,ready,correction;'))
def multi(s):
 i=s.index('wire signed [23:0] adjust=')
 j=s.index(';',i)
 return ((s[:i]+'''wire signed [23:0] adjust=0;
 assign correction=lut0[key0]+lut1[key1]+lut2[key2]'''+s[j:])
 .replace('module encoder(', 'module encoder(output [1:0] correction,')
 .replace('module net(input clk','module net(input [1:0] correction,input clk')
 .replace('subtotal<=0;finalsum<=0;', "subtotal<=0;finalsum<=-(correction*128);")
 .replace('wire go,ready;','wire go,ready;wire [1:0] correction;'))
