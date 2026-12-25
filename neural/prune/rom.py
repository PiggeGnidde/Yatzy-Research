import sys,re,subprocess,random
rules,model=sys.argv[1].split(':')
s=subprocess.check_output([sys.executable,'rtl.py',rules],text=True)
a=list(map(int,open(model).read().split()))[3:]
c=[k for k in range(16) if a[6208+k]]
h=[j for j in range(64) if any(a[64*i+j] for i in range(81))]
if len(sys.argv)>2:random.Random(int(sys.argv[2])).shuffle(h)
rom={}
def put(addr,v):
 if v:rom[addr]=abs(v)+16*(v<0)
for j,r in enumerate(h):
 for i in range(81):
  put(64*j+i if i<64 else 4096+j if i==64 else 7168+16*j+i-65,a[64*i+r])
 for k,l in enumerate(c):put(5120+64*k+j,a[5184+r*16+l])
for k,l in enumerate(c):put(6144+k,a[6208+l])
if model=='g64-16pfr' and len(sys.argv)==2:
 assert rom=={int(i):int(v) for i,v in re.findall(r'^(\d+):token=(\d+);',s,re.M)}
i=s.index('case(addr)')+10;j=s.index('default:token=',i)
s=s[:i]+'\n'+''.join(f'{k}:token={rom[k]};\n' for k in sorted(rom))+s[j:]
print(s.replace('H=53;',f'H={len(h)};'))
