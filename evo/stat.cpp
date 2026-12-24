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
 init();Policy pol(argv[1]);ifstream in("training",ios::binary);Sample s;double sum[16][3]={},t[3]={};map<string,double>x;
 int N=0;while(in.read((char*)&s,sizeof s)){
 int i=s.i,m=s.m,b=s.b,r=s.r;
 F q=baseline(i,m,r);features(i,m,b,r,[&](int f,int a,int v){q[a]+=pol.w[(r?H:0)+f]*v;});
 int j=select(q);int k[16];int n=options(i,m,k);int y=min_element(s.loss.begin(),s.loss.begin()+n)-s.loss.begin();
 auto f=[&](int z)->string{if(z==126)return "stop";if(z==0)return "none";if(z&128)return "str";if(z==96||z==112)return "high";if(pc(z)==2)return "2pair";int u=__builtin_ctz(z);return to_string(D[i].c[u])+(m>>(u-1)&1?"open":"closed");};
 if(r)x[f(k[j])+" -> "+f(k[y])]+=s.loss[j];
 else x[name[j]]+=s.loss[j];
 sum[pc(m)][r]+=s.loss[j];t[r]+=s.loss[j];N++;}
 for(int j=1;j<=15;j++){cout<<j;for(int r=0;r<3;r++)cout<<" "<<round(sum[j][r]*4500/N)/100;cout<<endl;}
 for(auto v:t)cout<<v*45/N<<" ";cout<<endl;
 for(auto [s,v]:x)if(v*45/N>.075)cout<<s<<" "<<v*45/N<<endl;
}
