from combine import combine
import sys
a,b=map(int,sys.argv[1:])
s=combine(0,0,5,-1)
print(s.replace('x[57]=lc*16;',f'x[58]=({a}*$signed(x[41])+{b}*$signed(x[61]))>>>2;x[57]=lc*16;'))
