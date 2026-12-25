#include "teach.h"
struct Node{int f,t,l,h,v;};
inline bool tracing=false;inline Node* visited[1024];inline int nv=0;
struct Tree{
 vector<Node> q;
 void load(string file){ifstream in(file);int n;assert(in>>n);q.resize(n);for(auto &u:q)in>>u.f>>u.t>>u.l>>u.h>>u.v;assert(in);}
 int run(int*x){int j=0;while(q[j].l>=0){auto&u=q[j];j=x[u.f]<=u.t?u.l:u.h;}if(tracing)visited[nv++]=&q[j];return q[j].v;}
};
Tree H,R[4],C[15];int order[15];bool cascade;int feedback=1;
void load(string n){cascade=isalpha(n.back());if(cascade){
 string tag=n.substr(n.size()-1);n.pop_back();H.load("h"+n);
 ifstream in("order"+tag);for(int& i:order)in>>i;
 for(int i=0;i<14;i++)C[order[i]].load("c"+tag+"_"+to_string(order[i]));return;}
 H.load("h"+n);for(int z=0;z<4;z++)R[z].load("r"+n+"_"+to_string(z));}
inline int budget=3;
#ifdef ADAPT
int stop[128];
struct Read{Read(){ifstream f("stop.dat");int i,n;double x,y;for(int z=0;z<128;z++){f>>i>>n>>x>>y>>stop[z];assert(f&&i==z);}}} readtable;
#endif
inline thread_local int used;
int play(int m,int r,int j,int k){
 int x[32]={};for(int l=0;l<15;l++)x[l]=m>>l&1;x[15]=r;x[16]=k;
 for(int l=0;l<6;l++)x[17+l]=a[j][l];
used=0;
 if(k){int u=j;
 for(int pass=0;pass<budget;pass++){
 int prev=u;u=j;used++;
 for(int i=5;i>=0;i--)if(int c=a[j][i]){
 x[23]=i;x[24]=c;x[25]=m>>i&1;int h=H.run(x);x[26+i]=(feedback&1)&&(h!=0);
 int count=h==2?c:h;while(c-->count)u=dn[u][i];}
#ifdef ADAPT
 if(pass==0){int id=64*(k-1);for(int i=0;i<6;i++)id+=(a[u][i]>0)<<i;if(stop[id])break;}
#endif
 if(pass&&prev==u)break;
 }
 if(u!=j)return u;}
 if(cascade){
 int alt=-1;
 for(int i:order)if(m>>i&1){alt=i;if(i==order[14]||C[i].run(x))break;}
 return 210+alt;}
 int p=0;for(int z=3;z>=0;z--){
 for(int l=0;l<4;l++)x[23+l]=(feedback==1||feedback==2)&&(p>>l&1);
 int mask=(1<<(1<<z))-1;
 if((m>>(p+(1<<z))&mask)&&(!(m>>p&mask)||R[z].run(x)))p+=1<<z;}
 assert(m>>p&1);return 210+p;
}
