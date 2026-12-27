from pathlib import Path
import re,sys
s=Path(sys.argv[1]).read_text()
o=''
for l in s.splitlines()[:7]:
 n=l.split()[1].split('=')[0]
 o+='const int '+n+'A[]={' +l.split('[')[1].split(']')[0]+'};\n'
 if n!='W':o+='int '+n+'(int i){return '+n+'A[i];}\n'
o+='int activate(int v){'+s.split('function activate(a){')[1].split('}')[0].replace('let v=signed(a),','int ').replace('let ','int ').replace('clip(signed(','clamp((')+'}\n'
o+='int neural(int mask,int r,int j,int c,bool first){int u[7]={},m[15],x[64]={},rows=__builtin_popcount(mask),ww=w[mask&63],mar=6*ww-2*r+1,live=r>0&&r<=5*ww,wr=c>=0,ff=c+1;for(int i=0;i<15;i++)m[i]=mask>>i&1;int s=0,n=0,k=0,l=0,f=0,g=0,sm=0,lc=0,hits=0,tot=0,ta=0,tb=0,mult,twos;for(int i=1;i<=6;i++){u[i]=a[j][i-1];n+=u[i];s+=i*u[i];}auto norm=[](int a,int b){return clamp(a*(b>>4),-1024,1024)*2;};\n'
z=s[s.index('  let h=r==='):s.index('  let raw=bits')]
z=re.sub(r'x.splice.*','x[0]=1024;x[1]=tenth(rows);x[2]=divn(rows);x[3]=root(mask&63);x[4]=h;x[5]=live*1024;for(int i=6;i<15;i++)x[i]=1024*m[i];',z)
z=re.sub('  let rank=.*','',z).replace('x.fill(0,15);','fill(x+15,x+64,0);').replace('score[c]*1024','0').replace('[6144','((int[]){6144').replace('0][c-6]','0})[c-6]').replace('let ','int ').replace('===','==').replace('>>>','>>').replace('u[ff],','u[ff],')
for line in z.splitlines():o+=line+(';' if not line.endswith((';','{','}')) else '')+'\n'
o+='int raw[48];long long key=mask+32768*r;if(wr)key|=(1LL<<44)|(1LL*c<<40)|((c<6?1LL*u[ff]:0)<<45);else{key|=1LL*first<<39;for(int i=1;i<=6;i++)key|=1LL*u[i]<<(18+3*i);}for(int i=0;i<48;i++)raw[i]=key>>i&1; int corr=0;\n'
for lut,parts in re.findall(r'Number\((0x\w+)n>>BigInt\(\[(.*?)\].reduce',s):
 o+='corr+=('+lut+'ULL>>('+'+'.join('('+p+')*'+str(32>>i) for i,p in enumerate(parts.split(',')))+'))&1;\n'
o+='''
int layer[23];
for(auto &v:x)v=clamp((v+16)>>5,-512,511);
for(int i=0;i<23;i++){int v=0;for(int h=0;h<64;h++)v+=WA[64*i+h]*x[h];layer[i]=activate(v);}
int v=prior-128*corr;
for(int i=0;i<21;i++){int z=0;for(int h=0;h<23;h++)z+=WA[2048+64*i+h]*layer[h];v+=activate(z)*WA[3392+i];}
return v;
}
'''
Path('model.inc').write_text(o)
o=o.replace('f=i}', 'f=i;}').replace('l=y}', 'l=y;}').replace('tb=a2}', 'tb=a2;}').replace('~v:v\n','~v:v;\n').replace('0)\n return','0);\n return').replace('2047)\n','2047);\n')
Path('model.inc').write_text(o)
o='thread_local int lastlayer[21];\n'+o.replace('v+=activate(z)*WA','lastlayer[i]=activate(z);v+=lastlayer[i]*WA')
Path('model.inc').write_text(o)
