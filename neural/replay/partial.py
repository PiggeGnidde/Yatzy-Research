from pathlib import Path
src=Path('twin.py').read_text().split("if __name__")[0]
src=src.replace('33000','41000').replace('64];A=[0]*5;B=[0]*5','64,64];W.append(W[1].copy());A=[0]*6;B=[0]*6')
src=src.replace('gr=[0]*5','gr=[0]*6').replace('h@P[1]', 'h@P[5 if role else 1]').replace('gr[1]+=','gr[5 if role else 1]+=').replace('dz@P[1].T','dz@P[5 if role else 1].T')
src=src.replace('if kind:', 'if False:').replace('for j,g in enumerate(gr):','''for j,g in enumerate(gr):
   if j<3 and not (kind and j==0 and t>10000):continue''').replace('-.00045*','-(.00004 if j==0 else .0012)*')
src=src.replace('print(delta,file=fp)','print(delta,file=fp)').replace('zip(P,M)','zip(P[:5],M)').replace('print(delta,file=fp)','print(delta,file=fp);np.savetxt(fp,np.rint(P[5]*64),fmt="%d")')
exec(src)
mp.Pool(4).map(train,[('p0',0,.3,0),('p1',1,.3,0),('p2',0,.08,1),('p3',1,.08,1)])
