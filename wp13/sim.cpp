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
 for(int i=0;i<210;i++)for(int l=0;l<7776;l++){int j=i,k=l;while(j<210)j=child[j][k%6],k/=6;rolls[i][l]=j-210;}
 uniform_int_distribution<int> rnd(0,7775);
 for(int block=0;block<10;block++){
 int hist[46][375]={};
 for(int n=0;n<N/10;n++){
 int a=max(0,332-g),b=mode?min(42,374-g):0,m=M,score=0,l=0;
 while(m){
 auto &p=get(m,a,b);
 int i=0,j=0;
 for(int r=2;r>=0;r--){i=rolls[j][rnd(rng)];l++;j=p.a[r][i];if(j>=210)break;}
 if(j==225){score=0;break;}
 j-=210;assert(j>=0&&(m>>j&1));int s=pts[j][i];score+=s;m^=1<<j;
 if(mode){int c=target[j]-s,na=j<6?a:max(0,a-c);b+=a-na-c;a=na;}
 else if(j<6)b=min(63,b+s);
 }
 if(!m){if(mode){score+=50;assert(score==g+a+b);}else if(b==63)score+=50;}
 hist[l][score]++;
 }
 for(int l=1;l<=45;l++)for(int s=0;s<=374;s++)if(hist[l][s])cout<<block<<" "<<l<<" "<<s<<" "<<hist[l][s]<<"\n";
 cerr<<g<<" "<<block<<" "<<cache.size()<<endl;
 }
}
