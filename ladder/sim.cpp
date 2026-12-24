#include "model.h"
struct Policy{
 W w={};int ct=2;
 Policy(string fn){
 ifstream in(fn); assert(in);int f;string line;while(in>>f){in>>w[f];ct++;getline(in,line);}
 }
 int act(int i,int m,int b,int r){
 F q=baseline(i,m,r);
 features(i,m,b,r,[&](int f,int a,int v){q[a]+=w[(r?H:0)+f]*v;});
 int j=select(q);if(!r)return j;
 int k[16];options(i,m,k);return k[j];
 }
};
int main(int argc,char**argv){
 init();int N=atoi(argv[1]);unsigned seed=atoi(argv[2]);
 #pragma omp parallel for schedule(dynamic) num_threads(8)
 for(int a=3;a<argc;a++){
 Policy pol(argv[a]);mt19937 rng(seed);long long sum=0,sq=0;int bonus=0,yat=0,c300=0;
 for(int g=0;g<N;g++){
 int m=32767,b=0,t=0;
 while(m){
 int i=roll(rng);
 for(int r=2;r;r--){int k=pol.act(i,m,b,r);draw(i,k,roll(rng));}
 int j=pol.act(i,m,b,0);assert((m>>j)&1);int v=D[i].p[j];
 t+=v;if(j<6)b+=v;if(j==14&&v)yat++;
 m^=1<<j;
 }
 if(b>=63)t+=50,bonus++;sum+=t;sq+=t*t;c300+=t>=300;
 }
 #pragma omp critical
 cout<<argv[a]<<" "<<pol.ct<<" "<<fixed<<setprecision(6)<<1.*sum/N<<" "<<sqrt(1.*sq/N-pow(1.*sum/N,2))<<" "<<bonus<<" "<<yat<<" "<<c300<<endl;
 }
}
