#include "gp.h"
string name(int ix){
 if(ix>=420)return "R"+to_string(ix<456?(ix-420)/6+1:ix-449);
 string s;for(int f=6;f;f--)s+=string(a[ix%210][f-1],'0'+f);return s.empty()?"none":s;
}
int main(int argc,char**argv){
 beginGame();readV();prec=atoi(argv[1]);width=prec+7;readGP(argv[2]);Program p;p.load("b6.bin");int m=32767,r=63;
 float t[465];teach(m,r,t);p.reset(m,r);
 for(int j=210;j<462;j++)for(int k=2;k>=0;k--){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y);int best=0,u=0,v=0,q[48],b[48];
 string s;for(int f=6;f;f--)s+=string(a[j][f-1],'0'+f);
 for(int i=0;i<n;i++){
 q[i]=p.value(ix[i])+int(y[i])*1024;b[i]=q[i]-wild(bits(m,r,ix[i]));
 if(q[i]>q[v])v=i;if(b[i]>b[u])u=i;if(t[ix[i]]+y[i]>t[ix[best]]+y[best])best=i;}
 if(u!=v||s=="65331"){
 cout<<s<<" "<<k<<" "<<name(ix[u])<<" "<<name(ix[v])<<" "<<name(ix[best])<<" "<<t[ix[v]]+y[v]-t[ix[u]]-y[u]<<" "<<b[u]<<" "<<b[v]<<" "<<q[u]<<" "<<q[v];
 for(int i=0;i<groups.size();i++){auto &a=groups[i];int h=a.shift;a.shift=0;int t=q[v]-p.value(ix[v])-y[v]*1024-q[u]+p.value(ix[u])+y[u]*1024;a.shift=h;if(t)cout<<" "<<i+1<<"="<<t;}
 cout<<endl;}
 }}
