from pathlib import Path as P
s=P('trimmed.py').read_text().replace('u,r=P(sys.argv[1]).read_text().split()', 'u,r,*bias=P(sys.argv[1]).read_text().split()').replace('+50*512','+51*512')
i=s.index('print(s.replace')
s=s[:i]+'''if bias:
 table='reg signed [11:0] adj;always @* begin case(action)\\n'+''.join(f'{32+j}:adj={v};\\n' for j,v in enumerate(bias))+'default:adj=0;endcase end\\n'
 s=s.replace('reg [5:0] action,j;', 'reg [5:0] action,j;'+table).replace('sum<=sc*512;', 'sum<=sc*512+$signed(adj);')
'''+s[i:]
P('final.py').write_text(s)
for key in ['base','a4','c16','c64']:
 name,*a=P('cal'+key).read_text().split()
 P('k'+key).write_text(P(key).read_text().strip()+' '+' '.join(a)+'\n')
