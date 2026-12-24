#include "base.h"
#include "red/game.h"
int act(int,int,const int*,int);
double v[3][462];
double score(int m,int b,int j,int p){
 return p+V[m^(1<<j)][j<6?min(63,b+p):b];
}
double solve(int m,int b){
 fill(v[0]+210,v[0]+462,0.);
 for(int u=m;u;u&=u-1){
 int j=__builtin_ctz(u);
 for(int i=0;i<252;i++)v[0][i+210]=max(v[0][i+210],score(m,b,j,pts[j][i]));
 }
 for(int r=0;r<3;r++){
 auto w=v[r];
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=w[j];w[i]=s/6;}
 if(r<2){
 auto z=v[r+1];copy(w,w+462,z);
 for(int i=0;i<210;i++)for(int j:child[i])z[j]=max(z[j],z[i]);
 }
 }
 return v[2][0];
}
#include "init.h"
V[0][63]=50;
for(int m=1;m<=32767;m++)for(int b=0;b<=63;b++)if(ok[63^(m&63)][b])V[m][b]=solve(m,b);
cerr<<setprecision(13)<<"reference "<<V[32767][0]<<endl;
mt19937 rng(24122026);
long long decisions=0,errors=0;
double regret=0,worst=0;
for(int n=0;n<100000;n++){
 int total=0,b=0,m=32767;
 while(m){
 int x[3][5];for(auto& row:x)for(int &i:row)i=uniform_int_distribution<int>(1,6)(rng);
 int *d=x[0];solve(m,b);
 for(int r=2;r>=0;r--){
 int a=act(m,b,d,r);decisions++;
 Hand h={},k={};for(int i=0;i<5;i++){h[d[i]-1]++;if(a>=33&&!(a>>i&1))k[d[i]-1]++;}
 double best=v[r][ids.at(h)],chosen;
 if(a>=33){assert(a<=63&&r);chosen=v[r-1][ids.at(k)];
 for(int i=0;i<5;i++)if(a>>i&1)d[i]=x[3-r][i];
 }else{
 assert(a>=0&&a<15&&(m>>a&1));
 int p=value(a,d);assert(p==pts[a][ids.at(h)-210]);
 chosen=score(m,b,a,p);
 total+=p;if(a<6)b=min(63,b+p);m^=1<<a;
 }
 double e=best-chosen;assert(e>=-1e-8);
 if(e>1e-8)errors++,regret+=e,worst=max(worst,e);
 if(a<33)break;
 }
 }
 cout<<total+(b==63?50:0)<<'\n';
}
cerr<<"decisions "<<decisions<<" suboptimal "<<errors<<" regret/game "<<regret/100000<<" worst "<<worst<<endl;
}
