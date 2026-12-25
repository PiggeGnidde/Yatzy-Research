from pathlib import Path
s=Path('exact.cpp').read_text().replace('plan(p,m,r,depth,limit,v,stop,row);','''plan(p,m,r,1,5,v,stop,row);
 int raw[210];for(int j=0;j<210;j++)raw[j]=p.value(bits(m,r,j));''')
s=s.replace('if(k){L *q=', '''if(k==1){
 for(int j=210;j<462;j++)if(mass[j]){
 int cand[32]={},n=0;
 for(int u:legal[j]){
 int i=n;while(i>0&&raw[cand[i-1]]<raw[u]){cand[i]=cand[i-1];--i;}
 cand[i]=u;n=min(n+1,limit);}
 int u=cand[0];
 for(int i=1;i<n;i++)if(v[cand[i]]>v[u]||(v[cand[i]]==v[u]&&cand[i]<u))u=cand[i];
 if(v[u]>=stop[j])mass[u]+=mass[j],mass[j]=0;}
 }else if(k){L *q=''')
Path('top.cpp').write_text(s)
