def cells(file):
 regs=[];scores=[]
 for line in open(file):
  x=list(map(int,line.split()))
  for j in range(2):
   regs.append((x[3*j:3*j+3],x[6+j],x[8+j]))
 n=len(regs)
 yield f'reg [{n-1}:0] rbits;'
 yield f'wire [{n-1}:0] statebits=phase==0?0:rbits;'
 def bit(i):
  return f'raw[{i}]' if i<48 else f'statebits[{i-48}]'
 for i,(ins,t,w) in enumerate(regs):
  yield f"wire [15:0] truth{i}=16'h{t:04x};"
  yield f"wire [3:0] ix{i}="+'{'+','.join([bit(48+(i^1))]+[bit(k) for k in ins[::-1]])+'};'
  yield f'always @(posedge clk) if(phase<4) rbits[{i}]<=truth{i}[ix{i}];'
  if w:scores.append(f'(rbits[{i}]?({w}):0)')
 yield 'wire signed [23:0] adjust='+' +\n'.join(scores)+';'
