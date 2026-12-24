#include "gp.h"
int main(){beginGame();Program b,p;b.load("b4.bin");p.load("one.gp");readV();
 int m=32767;b.reset(m,63);p.reset(m,63);float t[465]={};teach(m,63,t);
 auto name=[](int j){string s;if(j>=420)return string("row")+to_string(j<456?(j-420)/6+1:j-449);
 for(int i=6;i>0;i--)s+=string(a[j%210][i-1],'0'+i);return s.empty()?string("none"):s;};
 for(int j=210;j<462;j++){
 int ix[48];float y[48];int n=actions(m,j,2,ix,y),u=0,v=0,w=0;
 for(int i=1;i<n;i++){
 if(b.value(ix[i])+1024*y[i]>b.value(ix[u])+1024*y[u])u=i;
 if(p.value(ix[i])+1024*y[i]>p.value(ix[v])+1024*y[v])v=i;
 if(t[ix[i]]+y[i]>t[ix[w]]+y[w])w=i;}
 if(u!=v){for(int i=6;i>0;i--)cout<<string(a[j][i-1],'0'+i);
 for(int i:{u,v,w})cout<<" "<<name(ix[i])<<" "<<b.value(ix[i])+1024*y[i]<<" "<<p.value(ix[i])+1024*y[i]<<" "<<t[ix[i]]+y[i];
 cout<<"\n";}
 }}
