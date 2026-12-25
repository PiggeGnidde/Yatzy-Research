#include "policy.h"
int main(){
 prepare();readV();precision=11;cap=0;samples=36;Policy p;p.load("12-12-12");int step=p.rr[0][7].step;
 for(int f:{1,5,4,0,2,3})for(int g=5;g>=0;--g)if(g!=f){
 D d={};d[f]=4;d[g]=1;int j=idx.at(d);
 for(int m=32767;m>=1;m--)if(!(m&258)&&__builtin_popcount(m)>=5&&!(m&(1<<f))){
 int r=3*w[m&63];int h; p.rr[0][7].step=0;p.reset(m,r);int u=p.choose(m,r,j,2,h);
 if(u>=420||a[u%210][f]!=4)continue;
 p.rr[0][7].step=step;p.reset(m,r);int v=p.choose(m,r,j,2,h);
 if(u==v)continue;
 float t[465]={};teach(m,r,t);auto val=[&](int a){return t[a]+(a>=420?score[a>=456?a-450:(a-420)/6][j]:0);};
 int best=u,ix[48];float y[48];int n=actions(m,j,2,ix,y);for(int i=0;i<n;i++)if(val(ix[i])>val(best))best=ix[i];
 if(best==v&&v<420&&val(v)>val(u)+0.4){cout<<"four "<<f+1<<" fifth "<<g+1<<" m "<<m<<" r "<<r<<" before "<<u<<" after "<<v<<" gain "<<val(v)-val(u)<<" open";for(int i=0;i<15;i++)if(m>>i&1)cout<<" "<<i;cout<<endl;for(int a1=0;a1<6;a1++)cout<<a[v%210][a1]<<" ";cout<<endl;return 0;}
 }}}
