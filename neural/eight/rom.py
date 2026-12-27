from pathlib import Path
import numpy as np,sys
name=sys.argv[1]
s=Path('dreplay/chip.sv').read_text()
d=Path('d'+name);d.mkdir(exist_ok=True)
w=np.array(open(name+'.txt').read().split()[3:],int)
r=np.zeros(4096,int)
r[:2048].reshape(32,64)[:,:52]=w[:1664].reshape(52,32).T
r[2048:2560]=w[1664:2176].reshape(32,16).T.ravel()
r[3840:3856]=w[-16:]
assert max(abs(r))<=127
print(name,'zbound',abs(r[2048:2560]).reshape(16,32).sum(1).max()*4095)
if name.startswith(('book','thin')):
 vals,ind=np.unique(abs(r[:2560]),return_inverse=True)
 print(name,len(vals))
 width=(len(vals)-1).bit_length()
 r0=abs(r)+256*(r<0)
 r0[:2560]=ind+256*(r[:2560]<0)
 dec='reg [6:0] magnitude;wire [8:0] code=rom[wa];\nalways @* begin case(code['+str(width-1)+':0])\n'
 for k,v in enumerate(vals):dec+=f'{k}:magnitude={v};\n'
 dec+="default:magnitude=0;endcase end\nwire [8:0] coef=stream?code:{code[8],1'b0,magnitude};"
 s=s.replace('wire [8:0] coef=rom[wa];',dec)
 assert (vals[r0[:2560]&127]==abs(r[:2560])).all()
else:r0=abs(r)+256*(r<0)
(d/'chip.sv').write_text(s)
(d/'weights.hex').write_text(''.join(f'{v:03x}\n' for v in r0))
