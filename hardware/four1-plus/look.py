from pathlib import Path
s=Path('eval.cpp').read_text().replace('void init(int m)','void init(int m,int r,int mode)').replace('unsigned data=rom[m];','''unsigned data=rom[m];
 bool ok=__builtin_popcount(m)<=4&&(!r||r>5*w[m&63]);
 int h[15][6];
 if(!ok)for(int i=0;i<15;i++)if(m>>i&1)for(int y=0;y<=(i<6?5:0);y++){
 int j=0;for(int z=0;z<5;z++)j=up[j][z<y?i:i==0?1:0];
 h[i][y]=neural(m,r,j,i,false)+(mode&4?residual(m,r,j,ids[j][i],0):0);
 }''').replace('if(z>b[j])','if(!ok)z=65536+score[i][j]*1024+h[i][i<6?a[j][i]:0];if(z>b[j])').replace('if(ok&&(k?mode&2:mode&1)){End e;e.init(m);','if((ok&&(k?mode&2:mode&1))||(k&&(mode&(k==1?8:16)))){End e;e.init(m,r,mode);').replace('0,1,3,5,7','3,7,15,23,31')
Path('look.cpp').write_text(s)
