import subprocess,sys
s=subprocess.check_output([sys.executable,'lean.py',*sys.argv[1:]],text=True)
a=list(map(int,open(sys.argv[1].split(':')[1]).read().split()))[3:]
h=[sum(max(0,a[i*64+j]) for i in range(81)) for j in range(64)]
z=[max(sum(max(0,a[5184+16*j+k]*sign)*h[j] for j in range(64)) for sign in [-1,1]) for k in range(16)]
assert max(z)<16384 and max(sum(max(0,sign*a[6208+k])*z[k] for k in range(16)) for sign in [-1,1])+40000<524288
print(s.replace('[16:0] z','[14:0] z').replace('[22:0]','[19:0]'))
