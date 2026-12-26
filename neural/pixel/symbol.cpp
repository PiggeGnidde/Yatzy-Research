#include<bits/stdc++.h>
using namespace std;
int w[64];
#include "expr.h"
struct Sample{int x[30];float r,wt;};
int main(){
 for(int i=1;i<64;i++)w[i]=w[i&(i-1)]+1+__builtin_ctz(i);
 vector<Sample>D;float a[7];mt19937 rng(3486);
 while(fread(a,4,7,stdin))if(rng()%25==0){
 Sample s;args(a[0],a[1],a[2],s.x);s.r=16*(a[3]-a[4]);s.wt=.1+exp(-a[5]/2);D.push_back(s);}
 for(int it=0;it<96;it++){
 shuffle(D.begin(),D.end(),rng);
 auto train=[&](Expr&e,int num){double s[8]={},h[8]={};
 for(int j=0;j<num;j++){auto& d=D[j];int k=e.bin(d.x);s[k]+=d.r*d.wt;h[k]+=d.wt;}
 e.op=0;double a[2]={},b[2]={};for(int k=0;k<8;k++){int c=s[k]>0;e.op|=c<<k;a[c]+=s[k];b[c]+=h[k];}
 e.y=clamp(int(round(.55*a[1]/(b[1]+2))),-128,127);e.n=clamp(int(round(.55*a[0]/(b[0]+2))),-128,127);
 return e.y*(2*a[1]-e.y*b[1])+e.n*(2*a[0]-e.n*b[0]);};
 Expr best{};double z=-1;
 for(int j=0;j<180;j++){
 Expr e=best;
 auto change=[&](int& ix,int&t){ix=rng()%30;t=D[rng()%D.size()].x[ix]-(rng()%2);};
 if(j<30||rng()%3==0)change(e.a,e.t);
 if(j<30||rng()%3==0)change(e.b,e.u);
 if(j<30||rng()%3==0)change(e.c,e.v);
 double q=train(e,4096);if(q>z)best=e,z=q;}
 train(best,D.size());
 for(auto& d:D)d.r-=best.eval(d.x);
 cout<<best.a<<" "<<best.b<<" "<<best.c<<" "<<best.t<<" "<<best.u<<" "<<best.v<<" "<<best.op<<" "<<best.y<<" "<<best.n<<endl;
 }}
