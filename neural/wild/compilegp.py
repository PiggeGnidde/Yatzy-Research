import sys
def parse(file):
 for line in open(file):
  n,h,l,*v=map(int,line.split());yield h,l,list(zip(*[iter(v)]*3))
def expr(k,a,b):
 return ['0',f'!({a}|{b})',f'(!{a}&{b})',f'(!{a})',f'({a}&!{b})',f'(!{b})',f'({a}^{b})',f'(!({a}&{b}))',f'({a}&{b})',f'(!({a}^{b}))',b,f'(!{a}|{b})',a,f'({a}|!{b})',f'({a}|{b})','1'][k]
def compilegp(file,sv=False):
 values=[]
 for i,(h,l,gs) in enumerate(parse(file)):
  v=[f'raw[{j}]' if sv else f'((raw>>{j})&1)' for j in range(48)]
  for a,b,k in gs:v.append(expr(k,v[a],v[b]))
  if sv:
   yield f"wire [63:0] lut{i}=64'h{l:016x};"
   yield f"wire [5:0] key{i}="+'{'+','.join(v[-6:][::-1])+'};'
   values.append(f'(lut{i}[key{i}]?({h}):0)')
  else:
   x='|'.join(f'({a}<<{j})' for j,a in enumerate(v[-6:]))
   values.append(f'(int(({l}ull>>({x}))&1)*({h}))')
 yield ('wire signed [23:0] adjust=' if sv else 'inline int circuit(unsigned long long raw){return ')+(' +\n'.join(values) or '0')+(';' if sv else ';}')
if __name__=='__main__':print(*compilegp(sys.argv[1]),sep='\n')
