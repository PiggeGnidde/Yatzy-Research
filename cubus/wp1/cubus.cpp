#include<bits/stdc++.h>
#include<omp.h>
using namespace std;
using P=array<double,6>;
using A=array<int,5>;
struct Node{int child[6],par[5],n=0,g=0,c=0,s[15]={};};
struct Choice{int h,k;double w;};
struct Board{
 vector<Node>a; vector<int> starts; map<A,int> idx; vector<A> hands;vector<Choice> ch;vector<int> offset;
 int F,N,b;
 A sortg(A x){sort(x.begin(),x.begin()+b);sort(x.begin()+b,x.end());return x;}
 Board(int split,Board*ref):b(split){
 for(int l=0;l<=5;l++){
 starts.push_back(a.size());
 for(int i=0;i<16807;i++){
 A x;int t=i;for(int &v:x)v=t%7,t/=7;
 if(count(x.begin(),x.end(),0)!=5-l||x!=sortg(x))continue;
 idx[x]=a.size();a.push_back({});hands.push_back(x);
 }}
 N=a.size();F=starts[5];
 for(int i=0;i<N;i++){
 auto x=hands[i];auto& r=a[i]; A y=x;sort(y.begin(),y.end());r.c=ref?ref->idx.at(y):i;
 if(i<F){int j=find(x.begin(),x.end(),0)-x.begin();r.g=j>=b;for(int f=1;f<=6;f++){auto z=x;z[j]=f;r.child[f-1]=idx.at(sortg(z));}}
 for(int j=0;j<5;j++)if(x[j]&&(j==0||j==b||x[j]!=x[j-1])){auto z=x;z[j]=0;r.par[r.n++]=idx.at(sortg(z));}
 if(i<F)continue;
 int cnt[7]={};for(int f:x)cnt[f]++,r.s[f-1]+=f,r.s[13]+=f;
 for(int f=1;f<=6;f++){
 if(cnt[f]>=2){if(r.s[6])r.s[7]=r.s[6]+2*f;r.s[6]=2*f;}
 if(cnt[f]>=3)r.s[8]=3*f;
 if(cnt[f]>=4)r.s[9]=4*f;
 if(cnt[f]==5)r.s[14]=50;}
 if(r.s[7]&&r.s[8])r.s[12]=r.s[13];
 if(!r.s[6]){if(!cnt[6])r.s[10]=15;if(!cnt[1])r.s[11]=20;}
 if(ref){offset.push_back(ch.size());map<pair<int,int>,int>d;int tot[462]={};
 for(int m=0;m<32;m++){auto z=x;for(int j=0;j<5;j++)if(m>>j&1)z[j]=0;
 int k=idx.at(sortg(z)),h=a[k].c;d[{h,k}]++;tot[h]++;}
 for(auto [hk,w]:d)ch.push_back({hk.first,hk.second,double(w)/tot[hk.first]});}
 }offset.push_back(ch.size());
 }
};
struct Model{P p[2];vector<double> V;int mode;
 Model(P x,P y,int m):p{x,y},V(32768*65),mode(m){}};
int cap[64],nxt[32768][15];vector<int> states[16];
int id(int m,int d){return m*65+(d<=0?0:d>cap[m&63]?64:d);}
struct Policy{int score[462],hold[2][462];};
double solve(Board&B,Model&M,int key,Policy&pol){
 int mask=key/65,d=key%65;bool fair=M.mode==0,blind=M.mode==1;
 double v[17000],cost[462];int act[462];auto a=B.a.data();
 int ids[15],n=0;for(int m=mask;m;m&=m-1)ids[n++]=__builtin_ctz(m);
 for(int i=B.F;i<B.N;i++){
 int c=a[i].c;
 if(i>B.F&&a[i-1].c==c)continue;
 double z=-1;int best=-1;
 for(int j=0;j<(blind?1:n);j++){int f=blind?pol.score[c]:ids[j];int s=a[i].s[f];
 int nd=d==64?64:d-(f<6?s:0);
 double q=s+(d>0&&nd<=0?50:0)+M.V[id(mask^(1<<f),nd)];
 if(q>z)z=q,best=f;}
 cost[c]=z;if(fair)pol.score[c]=best;
 }
 for(int i=B.F;i<B.N;i++)v[i]=cost[a[i].c];
 for(int r=0;r<=2;r++){
 for(int i=B.F-1;i>=0;i--){auto &u=a[i];auto &p=M.p[u.g];double z=0;
 for(int j=0;j<6;j++)z+=p[j]*v[u.child[j]];v[i]=z;}
 if(r==2)return v[0];
 if(blind){double out[8000];
 for(int i=B.F;i<B.N;i++){
 int h=pol.hold[r][a[i].c];double z=0;
 for(int j=B.offset[i-B.F];j<B.offset[i-B.F+1];j++){auto &t=B.ch[j];if(t.h==h)z+=t.w*v[t.k];}
 out[i-B.F]=z;}
 copy(out,out+B.N-B.F,v+B.F);
 }else if(fair){
 act[0]=0;
 for(int i=1;i<B.N;i++){auto&u=a[i];int k=i;double z=v[i];for(int j=0;j<u.n;j++){int t=u.par[j];if(v[t]>z+1e-10)z=v[t],k=act[t];}v[i]=z;act[i]=k;if(i>=B.F)pol.hold[r][i]=k;}
 }else{
 for(int i=1;i<B.N;i++){auto&u=a[i];double z=v[i];for(int j=0;j<u.n;j++)z=max(z,v[u.par[j]]);v[i]=z;}
 }
 }abort();
}
int main(){
 for(int m=0;m<64;m++)for(int j=0;j<6;j++)if(m>>j&1)cap[m]+=5*(j+1);
 for(int m=1;m<32768;m++){set<int> ds{63};
 for(int j=0;j<6;j++)if(!(m>>j&1)){auto old=ds;for(int d:old)for(int k=1;k<=5;k++)ds.insert(max(0,d-k*(j+1)));}
 set<int> keys;for(int d:ds)keys.insert(id(m,d));for(int key:keys)states[__builtin_popcount(m)].push_back(key);}
 Board B(5,nullptr);
 P u;u.fill(1./6);Model M(u,u,0);
 for(int l=1;l<=15;l++){
 #pragma omp parallel for schedule(dynamic,32)
 for(int key:states[l]){Policy pol;M.V[key]=solve(B,M,key,pol);}
 }
 cerr<<setprecision(12)<<M.V[id(32767,63)]<<endl;
 mt19937 gen(428);uniform_int_distribution<int> dice(1,6);
 for(int game=0;game<30000;game++){
 int key=id(32767,63);
 for(int round=0;round<15;round++){
 Policy p;solve(B,M,key,p);A x={};int c;
 for(int r=2;r>=0;r--){
 for(int&i:x)if(!i)i=dice(gen);
 c=B.idx.at(B.sortg(x));int h=r?p.hold[r-1][c]:c;
 bool end=h==c;
 putchar(x[0]);putchar(end?1+(round==14):0);
 if(end){putchar(0);break;}
 int counts[7]={};for(auto f:B.hands[h])counts[f]++;
 A order={0,1,2,3,4};shuffle(order.begin(),order.end(),gen);
 for(int j:order)if(--counts[x[j]]<0)x[j]=0;
 putchar(!x[0]);
 }
 int f=p.score[c],d=key%65;
 key=id((key/65)^(1<<f),d==64?64:d-(f<6?B.a[c].s[f]:0));
 }
 }
}
