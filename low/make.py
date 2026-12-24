s=open('../extreme/tail.cpp').read()
s=s[:s.index(' V[0][63]')]+'''ifstream("../app/dist/client/values.bin",ios::binary).read((char*)V,sizeof V);
'''+s[s.index('int target'):]
s=s.replace('[46]','[121]').replace('for(int j=0;j<=45;j++) F[0][63][j]=1;', '''for(int b=0;b<=63;b++)for(int j=(b==63?50:0);j<=120;j++)F[0][b][j]=1;
static unsigned char act[32768][64][3][252];''').replace('max(0,63-upper)','0').replace('if(d[i]>d[j])','if(d[i]>d[j]+1e-12)')
s=s[:s.index(' double *dest')]+'''
 auto &A=act[m][b];
 for(int i=0;i<252;i++){
 A[0][i]=row[i];for(int r=1;r<3;r++)A[r][i]=min(210,k[r-1][210+i]);
 }
 double *dest=F[m][b];
 double trans[15][51]={};
 for(int i=0;i<252;i++)trans[row[i]][pts[row[i]][i]]+=prob[i+210];
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);
 for(int p=0;p<=target[j];p++)if(double w=trans[j][p]){
 auto nxt=F[m^(1<<j)][j<6?min(63,b+p):b];
 for(int l=p;l<=120;l++)dest[l]+=w*nxt[l-p];
 }}
 }
}
}
for(int i=0;i<=120;i++)cout<<i<<" "<<setprecision(15)<<F[32767][0][i]<<endl;
''' + open('mc').read()
open('low.cpp','w').write(s)
