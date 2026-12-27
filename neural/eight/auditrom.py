from pathlib import Path
import numpy as np,re
# Verify packed values, including the hidden-layer codebook lookup.
for name in 'control ignore pair book16 book32 book64 thin16 thin32'.split():
 d=Path('d'+name)
 w=np.array(open(name+'.txt').read().split()[3:],int)
 rom=np.array([int(t,16) for t in (d/'weights.hex').read_text().splitlines()])
 mag=rom&255
 dec=dict((int(i),int(v)) for i,v in re.findall(r'^(\d+):magnitude=(\d+);',(d/'chip.sv').read_text(),re.M))
 if dec:mag[:2560]=[dec[x] for x in mag[:2560]]
 vals=np.where(rom&256,-mag,mag)
 out=np.r_[vals[:2048].reshape(32,64)[:,:52].T.ravel(),vals[2048:2560].reshape(16,32).T.ravel(),vals[3840:3856]]
 assert np.array_equal(w,out)
 bounds=[abs(w[:1664].reshape(52,32)).sum(0).max()*1008,abs(w[1664:-16].reshape(32,16)).sum(0).max()*4095,abs(w[-16:]).sum()*4095]
 assert max(bounds)<2**23-128 and bounds[1]<2**22-128 and abs(w).max()<=127
 print(name,len(w),len(dec),*bounds)
assert Path('dfast/weights.hex').read_bytes()==Path('dreplay/weights.hex').read_bytes()
for v in range(-127,128):
 for x in (0,128):
  serial=sum((x<<j) for j in range(7) if abs(v)&(1<<j))
  assert serial==(abs(v)<<7 if x else 0)
print('binary multiplication magnitudes verified for 255 signed weights and 2 inputs')
