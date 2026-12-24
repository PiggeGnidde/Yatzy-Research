#include "base.h"
struct Edge{int next,j,p;int h[15];};
map<int,vector<Edge>> cache;
vector<Edge>& genedges(int m,int b){
 int key=m*64+b;
 if(cache.count(key))return cache[key];
 auto &r=cache[key];
 int idx[15][51]={};
 for(int h=0;h<252;h++){
 double maxv=-1;int j=-1;
 for(int z=m;z;z&=z-1){
 int i=__builtin_ctz(z),p=pts[i][h];double v=p+V[m^(1<<i)][i<6?min(63,b+p):b];if(v>maxv)j=i,maxv=v;
 }
 for(int z=m;z;z&=z-1){
 j=__builtin_ctz(z);int p=pts[j][h];if(p+V[m^(1<<j)][j<6?min(63,b+p):b]<maxv-1e-8)continue;
 if(!idx[j][p]){r.push_back({(m^(1<<j))*64+(j<6?min(63,b+p):b),j,p});idx[j][p]=r.size();fill(r.back().h,r.back().h+15,h);}
 auto &e=r[idx[j][p]-1];
 for(int i=0;i<15;i++)if(pts[i][h]>pts[i][e.h[i]])e.h[i]=h;
 }
 }
 return r;
}
map<int,vector<Edge>> valid;
map<int,bool> checked;
bool possible(int state,int budget){
 if(budget<0)return false;
 if(state<64)return budget==0;
 int key=state*16+budget;
 if(checked.count(key))return checked[key];
 for(auto e:genedges(state/64,state%64))if(possible(e.next,budget-e.p))valid[key].push_back(e);
 return checked[key]=valid.count(key);
}
struct Cell{short v;short edge;short slot;};
unordered_map<unsigned long long,Cell> mem;
using ll=unsigned long long;
int solve(int state,int budget,int mask,int need,bool trace=false){
 if(!mask)return need==0?0:-1000;
 ll key=(((ll)state*16+budget)*32768+mask)*64+need;
 if(!trace&&mem.count(key))return mem[key].v;
 Cell best={-1100,-1,-1};
 auto &r=valid[state*16+budget];
 for(int a=0;a<r.size();a++){auto &e=r[a];
 for(int z=mask;z;z&=z-1){
 int i=__builtin_ctz(z),p=pts[i][e.h[i]];
 int v=p+solve(e.next,budget-e.p,mask^(1<<i),max(0,need-(i<6?p:0)));
 if(v>best.v)best={(short)v,(short)a,(short)i};
 }}
 mem[key]=best;
 if(trace){
 auto &e=r[best.edge];int i=best.slot,h=e.h[i],p=pts[i][h];
 for(int j=0;j<6;j++)cout<<string(hands[h+210][j],49+j);
 cout<<" "<<e.j<<" "<<e.p<<" "<<i<<" "<<p<<endl;
 solve(e.next,budget-e.p,mask^(1<<i),max(0,need-(i<6?p:0)),true);
 }
 return best.v;
}
#include "init.h"
int low=1000;for(int h=0;h<252;h++){
 int s=0;for(int i=0;i<15;i++)s+=pts[i][h];
 if(s<low){low=s;cout<<"low "<<low<<" ";for(int j=0;j<6;j++)cout<<string(hands[h+210][j],49+j);cout<<endl;}
}
for(int i=0;i<=10;i++)cout<<i<<" "<<possible(32767*64,i)<<" "<<valid.size()<<endl;
for(int n:{0,63}){
 int v=solve(32767*64,10,32767,n,true);cout<<v<<" need "<<n<<" "<<mem.size()<<endl;
}
}
