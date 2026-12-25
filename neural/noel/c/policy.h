#include "teach.h"
const int I=41,N=128,OZ=21;
struct G{int x,y,z,t;};
struct Net{G g[N];int out[OZ];};
Net net;int steps,feedback=1;
void load(string name){ifstream f(name);f>>steps;for(auto&u:net.g)f>>u.x>>u.y>>u.z>>u.t;for(int &v:net.out)f>>v;assert(f);}
uint64_t raw(int m,int r,int j,int k){uint64_t x=m|(r<<15)|(k<<21);for(int i=0;i<6;i++)x|=uint64_t(a[j][i])<<(23+3*i);return x;}
int play(int m,int r,int j,int k){
 int v[I+N]={},w[N];auto x=raw(m,r,j,k);for(int i=0;i<I;i++)v[i]=x>>i&1;
 for(int t=0;t<steps;t++){int l=0;for(auto g:net.g)w[l++]=g.t>>(v[g.x]+2*v[g.y]+4*v[g.z])&1;copy(w,w+N,v+I);}
 if(k){int u=j;for(int i=0;i<6;i++)if(!v[net.out[i]])for(int q=0;q<a[j][i];q++)u=dn[u][i];if(u!=j)return u;}
 int y=0;for(int i=0;i<15;i++)y|=v[net.out[6+i]]<<i;
 return 210+__builtin_ctz((y&m)?y&m:m);
}
