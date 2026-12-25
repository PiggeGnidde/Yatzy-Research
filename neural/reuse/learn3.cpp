#include "loop3.h"
struct E{Mask64 a,b;float err;};
int main(){
 prepare();readV();precision=11;Policy p;p.load("12-26-12");vector<E> data;
 ifstream in("states",ios::binary);
 for(int t=0;t<600000;t++){
 int q[4];in.read((char*)q,16);assert(in);auto [m,r,j,i]=q;
 if(!(m&(m-1)))continue;
 for(int u=m;u;u&=u-1){int l=__builtin_ctz(u),id=ids[j][l];p.v[id]=p.val(m,r,id);}
 PairChoice a(p,m,j);assert(i==a.order[0]);
 for(int k=1;k<min(3,a.n);k++){
 int l=a.order[k],gap=a.v[i]-a.v[l];if(gap>80)continue;
 float z=16*(a.value(i,m,r,j)-a.value(l,m,r,j))-gap;
 data.push_back({pins(m,r,j,i),pins(m,r,j,l),clamp(z,-64.f,64.f)});}}
 mt19937 gen(78123);cerr<<data.size()<<endl;
 for(int step=1;step<=64;step++){
 vector<E> sample;for(int k=0;k<8192;k++)sample.push_back(data[gen()%data.size()]);
 Rule win{};double top=0;
 vector<Rule> pop(640);
 for(int round=0;round<4;round++){
 for(int k=0;k<640;k++){auto&t=pop[k];t=win;
 if(!round||k>=450)t={int(gen()%63),int(gen()%63),int(gen()%63),0,0};
 if(round&&k<450){int n=gen()%3;if(n==0)t.i=gen()%63;else if(n==1)t.j=gen()%63;else t.k=gen()%63;}}
 vector<double> scores(640);
 #pragma omp parallel for
 for(int k=0;k<640;k++){auto&t=pop[k];
 auto f=[&](Mask64 x){return ((x>>t.i&1)<<2)|((x>>t.j&1)<<1)|(x>>t.k&1);};
 double s[8]={};int w[8][8]={};
 for(auto&e:sample){int a=f(e.a),b=f(e.b);s[a]+=e.err;s[b]-=e.err;w[a][b]++;w[b][a]++;}
 double sum[128]={};int count[128]={};
 for(int mask=1;mask<128;mask++){
 int bit=__builtin_ctz(mask),rest=mask&(mask-1);sum[mask]=sum[rest]+s[bit];int n=count[rest];
 for(int j=0;j<8;j++)if(j!=bit)n+=(rest>>j&1)?-w[bit][j]:w[bit][j];
 count[mask]=n;double v=sum[mask]*sum[mask]/(n+35);if(v>scores[k])scores[k]=v,t.op=mask;}}
 for(int k=0;k<640;k++)if(scores[k]>top)top=scores[k],win=pop[k];}
 double num=0,den=0;for(auto&e:data){int d=win.hit(e.a)-win.hit(e.b);num+=d*e.err;den+=d*d;}
 win.step=clamp(int(round(.85*num/(den+100))),-63,63);
 for(auto&e:data)e.err-=win.step*(win.hit(e.a)-win.hit(e.b));
 cout<<win.i<<" "<<win.j<<" "<<win.k<<" "<<win.op<<" "<<win.step<<endl;
 }}
