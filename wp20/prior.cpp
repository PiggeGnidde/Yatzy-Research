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
 o<<run<<' '<<t<<' '<<score<<' '<<e.inc<<' '<<e.j<<' '<<st/64<<' '<<st%64<<' '<<forecast(st)<<' '<<mm<<' '<<ms<<' '<<mp<<' '<<mb<<' '<<nm<<' '<<a.size()<<' '<<ent<<' '<<hp<<' '<<ex<<' '<<m2-mu*mu<<' '<<ut<<' '<<lt<<' '<<bt;
 for(auto &f:one){o<<' '<<f[0].sv()+f[1].sv()-mu*mu;f[0]=f[1]={};}
 o<<'\n';
 }
 return o.str();
}
#include "init.h"
ifstream("values.bin",ios::binary).read((char*)V,sizeof V);
cerr<<V[32767][0]<<endl;
#pragma omp parallel for schedule(dynamic,32)
for(int m=1;m<=32767;m++)for(int b=0;b<64;b++)if(ok[63^(m&63)][b])policy(m,b);
cerr<<"built"<<endl;
static double *P[1<<21];P[root]=new double[375]();P[root][0]=1;
for(int t=0;t<=15;t++){
 double total[375]={},best[375]={},v[375]={},bstate[375]={},s2=0,probs[64][375]={};
 for(int m=32767;m>=0;m--)if(__builtin_popcount(m)==15-t){
 double sum[375]={};
 for(int b=0;b<=63;b++){
 int st=64*m+b;auto p=P[st];if(!p)continue;
 if(t==14)for(int i=0;i<375;i++)if(p[i])cerr<<i<<" "<<st<<" "<<setprecision(14)<<p[i]<<endl;int l=0,h=374;while(l<375&&!p[l])l++;while(h>=0&&!p[h])h--;
 for(int i=l;i<=h;i++){
 sum[i]+=p[i];total[i]+=p[i];probs[b][i]+=p[i];bstate[i]=max(bstate[i],p[i]);
 double x=forecast(st);v[i]+=p[i]*x;s2+=p[i]*x*x;
 }
 for(auto e:G[st]){
 auto &q=P[e.next];if(!q)q=new double[375]();
 assert(h+e.inc<=374);
 for(int i=l;i<=h;i++)q[i+e.inc]+=p[i]*e.w;
 }
 delete[]p;
 }
 for(int i=0;i<375;i++)best[i]=max(best[i],sum[i]);
 }
 double s=0,bs=0,bu=0,bm=0,ev=0;
 for(int i=0;i<375;i++)if(total[i]){
 double mb=0;for(auto &p:probs)mb=max(mb,p[i]);bu+=mb;
 s+=total[i];bm+=best[i];bs+=bstate[i];s2-=v[i]*v[i]/total[i];ev+=total[i]*i+v[i];
 }
 cout<<setprecision(10)<<t<<" "<<bm<<" "<<bs<<" "<<bu<<" "<<s2<<" "<<s<<" "<<ev<<endl;
 assert(abs(s-1)<1e-7&&abs(ev-248.439989378)<1e-6);
}
}
