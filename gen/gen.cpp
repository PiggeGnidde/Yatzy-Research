#include "engine.h"
struct Policy{unsigned char a[3][252];};
unordered_map<int,Policy> cache;
int g,mode;
double R;
Policy& get(int m,int a,int b){
 int key=(m*52+a)*64+b;
 auto [it,ins]=cache.try_emplace(key);Policy& p=it->second;if(!ins)return p;
 double d[462]={};int pol[462];
 for(int i=210;i<462;i++){pol[i]=225;if(!mode)d[i]=-10000;}
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);
 for(int i=210;i<462;i++){
 int s=pts[j][i-210],c=target[j]-s,na=j<6?a:max(0,a-c),nb=b-c+a-na;
 if(mode&&nb<0)continue;
 double v=mode?f[m^(1<<j)][na][nb]:s+V[m^(1<<j)][j<6?min(63,b+s):b];
 if(v>d[i]+1e-10)d[i]=v,pol[i]=210+j;
 }}
 for(int r=0;r<3;r++){
 if(r){
 for(int i=209;i>=0;i--){d[i]=0;for(int j:child[i])d[i]+=d[j];d[i]=d[i]/6;pol[i]=i;}
 for(int i=0;i<210;i++)d[i]-=(mode?1:R);
 for(int i=0;i<210;i++)for(int j:child[i])if(d[i]>d[j]+1e-10)d[j]=d[i],pol[j]=pol[i];
 }
 for(int i=210;i<462;i++)p.a[r][i-210]=pol[i];
 }
 return p;
}
int rolls[210][7776];
mt19937 rng;
int main(int argc,char**argv){
 init();g=atoi(argv[1]);mode=atoi(argv[2]);R=atof(argv[3]);int N=atoi(argv[4]);rng.seed(g*100+mode+777+int(R));
 if(!mode&&R){ ok[0][0]=1;
 for(int m=1;m<64;m++){
 int j=__builtin_ctz(m);
 for(int b=0;b<64;b++)if(ok[m&(m-1)][b])for(int k=0;k<=5;k++)ok[m][min(63,b+k*(j+1))]=1;
 }
 V[0][63]=50;
 for(int size=1;size<=15;size++){
 #pragma omp parallel for schedule(dynamic,8)
 for(int m=1;m<32768;m++)if(__builtin_popcount(m)==size)
 for(int b=0;b<64;b++)if(ok[63^(m&63)][b]){
 double d[462];fill(d,d+462,-10000.);
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);auto w=V[m^(1<<j)];
 for(int i=0;i<252;i++){int p=pts[j][i];d[i+210]=max(d[i+210],p+w[j<6?min(63,b+p):b]);}
 }
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){double s=0;for(int j:child[i])s+=d[j];d[i]=s/6;}
 if(r<2)for(int i=0;i<210;i++)d[i]-=R; if(r<2)for(int i=0;i<210;i++)for(int j:child[i])d[j]=max(d[j],d[i]);
 }
 V[m][b]=d[0]-R;
 }
 }
cerr<<"price "<<R<<" value "<<V[M][0]<<endl;}else if(!mode){ifstream fin("values.bin",ios::binary);fin.read((char*)V,sizeof V);assert(fin&&abs(V[M][0]-248.44)<.001);}
 else cerr<<g<<" res "<<solve(g,R,mode)<<endl;
if(!mode){for(auto &row:V)for(double x:row){float y=x;fwrite(&y,4,1,stdout);}return 0;}
bool up[64][43]={};up[0][0]=1;
for(int m=1;m<64;m++){
 int j=__builtin_ctz(m);
 for(int u=0;u<=42;u++)for(int k=0;k<=5&&u+k*(j+1)<=42;k++)if(up[m&(m-1)][u])up[m][u+k*(j+1)]=1;
}
bool down[512][90]={};down[0][0]=1;
for(int m=1;m<512;m++){
 int j=__builtin_ctz(m)+6;
 for(int i=0;i<252;i++)for(int x=target[j]-pts[j][i];x<90;x++)down[m][x]|=down[m&(m-1)][x-target[j]+pts[j][i]];
}
int D=max(0,332-g),U=min(42,374-g);
for(int m=1;m<=M;m++)for(int a=0;a<=D;a++){
 if(a&&!down[(M^m)>>6][D-a])continue;
 for(int b=0;b<=U;b++){
 if(a&&!up[(M^m)&63][42-b])continue;
 double x=f[m][a][b];if(x<=0)continue;
 unsigned key=(m*64+a)*64+b;float y=x;fwrite(&key,4,1,stdout);fwrite(&y,4,1,stdout);
 }
}
}
