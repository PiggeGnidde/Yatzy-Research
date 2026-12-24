#include "base.h"
#include "policy.h"
using LL=unsigned long long;
struct Path{int st;LL l,h;double w;};
struct S{double p=0,v=0;void add(double a,double b){p+=a;v+=a*b;}double sv(){return p?v*v/p:0;}};
struct R{int score,mask,upper;double v;};
const int root=32767*64;
thread_local double mask[32768],*state=new double[1<<21](),upper[64];
thread_local S top[4096],low[512],one[15][2],bonus[64];
double forecast(int st){return V[st/64][st%64]-50*(st%64==63);}
string sim(int run,bool decode){
 mt19937_64 rng(20261224000LL+run);
 int st=root,score=0;vector<Path>a={{root,0,0,1}},q;
 ostringstream o;o<<setprecision(9);
 for(int t=1;t<=15;t++){
 double u=generate_canonical<double,53>(rng);
 auto &g=G[st];auto e=g.back();for(auto r:g)if((u-=r.w)<=0){e=r;break;}
 score+=e.inc;st=e.next;
 if(!decode){o<<t<<' '<<score<<' '<<st/64<<' '<<st%64<<' '<<forecast(st)<<'\n';continue;}
 q.clear();double z=0;
 for(auto x:a)for(auto r:G[x.st])if(r.inc==e.inc){
 LL l=x.l,h=x.h;if(r.j<10)l|=LL(r.p+1)<<(6*r.j);else h|=LL(r.p+1)<<(6*(r.j-10));
 q.push_back({r.next,l,h,x.w*r.w});z+=x.w*r.w;
 }
 assert(z>0);
 sort(q.begin(),q.end(),[](auto&x,auto&y){return tie(x.l,x.h)<tie(y.l,y.h);});
 a.clear();
 for(auto x:q){x.w/=z;if(!a.empty()&&x.l==a.back().l&&x.h==a.back().h)a.back().w+=x.w;else a.push_back(x);}
 double mp=0,mm=0,ms=0,mb=0,mu=0,m2=0,ent=0,marg=0,hp=0,ex=0;
 for(auto x:a){
 int m=x.st/64,b=x.st%64;double w=x.w,v=forecast(x.st);
 mp=max(mp,w);mm=max(mm,mask[m]+=w);ms=max(ms,state[x.st]+=w);mb=max(mb,upper[b]+=w);
 mu+=w*v;m2+=w*v*v;hp-=w*log2(w);
 top[(m%64)*64+b].add(w,v);low[m/64].add(w,v);bonus[b].add(w,v);
 for(int j=0;j<15;j++)one[j][m>>j&1].add(w,v);
 }
 double ut=-mu*mu,lt=ut,bt=ut;int nm=0;
 for(auto x:a){
 int m=x.st/64,b=x.st%64;
 if(mask[m]){ent-=mask[m]*log2(mask[m]);nm++;mask[m]=0;}state[x.st]=0;upper[b]=0;
 auto &p=top[(m%64)*64+b],&r=low[m/64],&s=bonus[b];
 ut+=p.sv();lt+=r.sv();bt+=s.sv();p=r=s={};
 }
 for(auto &f:one){marg+=max(f[0].p,f[1].p);ex+=min(f[0].p,f[1].p);}
 if(t==14){
 map<int,double> dist;
 for(auto x:a)dist[x.st]+=x.w;
 for(auto [st,p]:dist){
 o<<run<<' '<<score<<' '<<st<<' '<<p;
 for(auto e:G[st])o<<' '<<e.inc<<' '<<e.w;
 o<<'\n';
 }
 return o.str();
 }
 for(auto &f:one){f[0]=f[1]={};}
 }
 return o.str();
}
#include "init.h"
ifstream("values.bin",ios::binary).read((char*)V,sizeof V);
cerr<<V[32767][0]<<endl;
#pragma omp parallel for schedule(dynamic,32)
for(int m=1;m<=32767;m++)for(int b=0;b<64;b++)if(ok[63^(m&63)][b])policy(m,b);
cerr<<"built"<<endl;
for(int j=0;j<15;j++)for(int b=0;b<64;b++){int s=(64<<j)+b;if(G[s].empty())continue;cerr<<s;for(auto e:G[s])cerr<<" "<<e.inc<<" "<<setprecision(14)<<e.w;cerr<<endl;}
int n=atoi(getenv("RUNS"));
#pragma omp parallel for schedule(dynamic,10)
for(int i=0;i<n;i++){
 auto s=sim(i,true);
 #pragma omp critical
 cout<<s;
}
}
