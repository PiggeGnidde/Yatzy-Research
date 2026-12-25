import re,functools,sys
nets={}
ends=[]
s=open(sys.argv[1]).read()
for gate,body in re.findall(r'\$_(NAND|NOT|DFF_P)_\s+[^;]*?\(\s*(.*?)\s*\);',s,re.S):
 pins=dict(re.findall(r'\.([A-Z])\(([^)]+)\)',body))
 if gate=='DFF_P':ends.append(pins['D'])
 else:nets[pins['Y']]=[v for k,v in pins.items() if k!='Y']
assert len(nets)==9066 and len(ends)==20
@functools.cache
def depth(x):
 return 0 if x not in nets else 1+max(map(depth,nets[x]))
print('D inputs',max(map(depth,ends)),'all gates',max(map(depth,nets)))
