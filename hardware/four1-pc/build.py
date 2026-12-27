from pathlib import Path
import re,json,sys
d=Path(sys.argv[1] if len(sys.argv)>1 else '../../neural/clock600/ice5')
s=(d/'chip.sv').read_text()
w=[0]*4096
for a,b in re.findall(r"(\d+):token=4'b([01]+)",s):
 t=int(b,2);w[int(a)]=[0,-2,10,-5,86,50,18,30][t%8]*(-1 if t&8 else 1)
js='const W='+json.dumps(w)+';\n'
for f in ['tenth','fifth','root','divn','over36','recip']:
 z=[int(y) for x,y in re.findall(r'(\d+):'+f+r'=(-?\d+)',s)]
 js+=f'const {f}=i=>{z}[i]||0;\n'
hold=s.split(' x[16]=mono')[1].split(' end')[0]
hold='x[16]=mono'+hold.replace('$signed','').replace('>>>','>>')
keys=re.findall(r'key\d=\{(.*?)\};',s)
luts=re.findall("lut[0-3]=64'h([0-9a-f]+)",s)
corr='+'.join(f'Number(0x{v}n>>BigInt([{k}].reduce((a,b)=>a*2+Number(b),0))&1n)' for k,v in zip(keys,luts))
tests=[list(map(int,l.split())) for f in ('original','mixed') for l in (d/(f+'.tsv')).read_text().splitlines()]
js+=Path('engine.js').read_text().replace('/*HOLD*/',hold).replace('/*CORR*/',corr)+'\nconst vectors='+json.dumps(tests)+';\n'
Path('engine.out.js').write_text(js)
import base64,zlib,struct,subprocess,tempfile
if len(sys.argv)>2:
 raw=Path(sys.argv[2]).read_bytes()
else:
 with tempfile.TemporaryDirectory() as tmp:
  subprocess.run(['g++','-O3','-fopenmp',str((d.parent/'game.cpp').resolve()),'-o','solve'],cwd=tmp,check=True)
  subprocess.run(['./solve'],cwd=tmp,check=True)
  raw=(Path(tmp)/'V').read_bytes()
assert len(raw)==16777216 and abs(struct.unpack('<d',raw[-8:])[0]-248.439989378)<1e-8
html=Path('ui.html').read_text().replace('/*ENGINE*/',js).replace('/*JUDGE*/',Path('judge.js').read_text())
Path('Four1-v3.html').write_text(html.replace('B64_DATA',base64.b64encode(zlib.compress(raw,3)).decode()))
