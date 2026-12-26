from pathlib import Path
import numpy as np
rng=np.random.default_rng(265)
d=Path('devo');d.mkdir(exist_ok=True)
s=Path('dz10/chip.sv').read_text()
rom=np.array([int(x,16) for x in Path('dz10/weights.hex').read_text().split()])
addr=np.arange(2048).reshape(32,64)[:,:52].ravel()
x=rom[addr];prev=np.r_[0,x[:-1]]
# A 9-bit state transition picks one previous bit or constant per bit, with optional inversion.
bits=(prev[:,None]>>np.arange(9))&1
bits=np.c_[bits,np.zeros(len(x),int)]
target=(x[:,None]>>np.arange(9))&1
def cost(g):
 y=bits[:,g%10]^(g>=10)
 miss=y^target
 return int((miss.any(1)).sum()*3+miss.sum()+3*(g!=9).sum())
pop=[np.full(9,9),np.arange(9)]+[rng.integers(20,size=9) for _ in range(30)]
for t in range(64):
 pop=sorted(pop,key=cost)[:8]
 if t%8==0:print(t,cost(pop[0]),pop[0])
 for i in range(32):
  a,b=rng.choice(8,2);g=np.where(rng.random(9)<.7,pop[a],pop[b]);g[rng.integers(9)]=rng.integers(20);pop.append(g)
g=min(pop,key=cost)
def term(i):return ('~' if i>=10 else '')+('hist[%s]'%(i%10) if i%10!=9 else "1'b0")
code=','.join(map(term,g[::-1]))
pred=(bits[:,g%10]^(g>=10))@(1<<np.arange(9))
rom[addr]^=pred
print(code,'literal bits before/after',sum(map(int.bit_count,map(int,x))),sum(map(int.bit_count,map(int,rom[addr]))))
v=0
for i,a in enumerate(addr):
 v=int(rom[a])^sum((int(k>=10)^((v>>(k%10))&1))<<j for j,k in enumerate(g))
 assert v==x[i]
s=s.replace('wire [8:0] coef=rom[wa];',"""reg [8:0] hist;
wire [8:0] generated={"""+code+"""};
wire [8:0] coef=rom[wa]^(layer?9'd0:generated);
always @(posedge clk)begin
 if(i==83)hist<=0;
 else if(i==93&&digit==7)hist<=coef;
end""")
(d/'chip.sv').write_text(s);(d/'weights.hex').write_text(''.join(f'{v:03x}\n' for v in rom))
