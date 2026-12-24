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
int main(){
 init();
 #pragma omp parallel for schedule(dynamic)
 for(int level:{5,10,15,20,30,60,100}){
 Policy pol("../ladder/B/4-"+to_string(level)+".w");mt19937 rng(48125672+level);
 int h[375]={};
 for(int g=0;g<600000;g++){
 int m=32767,b=0,t=0;
 while(m){
 int i=roll(rng);
 for(int r=2;r;r--){int k=pol.act(i,m,b,r);draw(i,k,roll(rng));}
 int j=pol.act(i,m,b,0);assert(m>>j&1);int v=D[i].p[j];
 t+=v;if(j<6)b+=v;m^=1<<j;
 }
 h[t+50*(b>=63)]++;
 }
 ofstream f("h"+to_string(level));for(auto v:h)f<<v<<endl;
 }}
