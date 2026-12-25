#include "policy.h"
struct PairChoice {
 int order[15],v[15],n=0;
 PairChoice(Policy&p,int m,int j){
 for(int u=m;u;u&=u-1){int i=__builtin_ctz(u),k=n++;v[i]=quant(p.v[ids[j][i]]+512*score[i][j]);
 while(k&&v[order[k-1]]<v[i])order[k]=order[k-1],--k;order[k]=i;}}
 double value(int i,int m,int r,int j){int x=score[i][j],z=i<6?max(0,r-x):r;return V[m^(1<<i)][z]+x+50*(r&&!z);}
};
using Features=array<int,55>;
Features inputs(PairChoice& a,int m,int r,int j){
 int x=a.order[0],y=a.order[1],g=a.v[x]-a.v[y];
 Features f={g,x,y,r};
 for(int i=0;i<15;i++)f[4+i]=m>>i&1,f[19+i]=x==i,f[34+i]=y==i;
 f[49]=score[x][j];f[50]=score[y][j];f[51]=r-3*w[m&63];f[52]=__builtin_popcount(m);
 f[53]=a.v[x];f[54]=w[m&63];return f;}
struct Tree{
 vector<array<int,4>> nodes;
 void load(string file){ifstream f(file);int a,b,l,r;while(f>>a>>b>>l>>r)nodes.push_back({a,b,l,r});assert(!nodes.empty());}
 bool flip(const Features& x)const{if(x[0]>128)return false;
 int i=0;while(nodes[i][0]>=0){auto&n=nodes[i];i=n[2+(x[n[0]]>n[1])];}
 return nodes[i][1];}
};
