#include "base.h"
static double W[32768][64][252];
static unsigned char act[32768][64][4][252];
int lim; char rule;double prob;
int sz[462],upper[64],bh[32768][64],offset[253],src[10000];double weights[10000];
void prep(){
 int l=0;
 for(int h=210;h<462;h++){
 offset[h-210]=l;
 vector<int> dice;
 for(int i=0;i<6;i++)for(int j=0;j<hands[h][i];j++)dice.push_back(i);
 map<int,double> dist;
 for(int x=0;x<32;x++){
 int k=__builtin_popcount(x);Hand a{};
 for(int j=0;j<5;j++)if(x>>j&1)a[dice[j]]++;
 double w=rule=='P'?pow(prob,k)*pow(1-prob,5-k):(k==lim?1./(int[]){1,5,10,10,5,1}[k]:0.);
 if(w)dist[ids[a]]+=w;
 }
 double sum=0;for(auto [i,w]:dist)src[l]=i,weights[l++]=w,sum+=w;
 assert(abs(sum-1)<1e-10);
 }
 offset[252]=l;
}

inline double expectation(double*d){
 for(int i=209;i>=0;i--){
 int*e=child[i];d[i]=(d[e[0]]+d[e[1]]+d[e[2]]+d[e[3]]+d[e[4]]+d[e[5]])/6;
 }
 return d[0];
}
double solve(int m,int b){
 double d[462]={};auto &A=act[m][b];
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z);int next=m^(1<<j);auto w=W[next];
 for(int h=0;h<252;h++){
 int p=pts[j][h];double v=p+w[bh[next][j<6?min(63,b+p):b]][h];
 if(z==m||v>d[h+210])d[h+210]=v,A[0][h]=j;
 }}

 for(int r=1;r<=3;r++){
 double start=expectation(d);
 if(r==3&&m==32767)return start;
 if(r==3&&(rule=='P'||rule=='R')){
 for(int h=0;h<252;h++){
 double s=0;for(int l=offset[h];l<offset[h+1];l++)s+=weights[l]*d[src[l]];
 W[m][b][h]=s;
 }
 return 0;
 }
 int best[462];iota(best,best+462,0);
 if(r==3)for(int i=0;i<462;i++)if(sz[i]>lim||(rule=='E'&&sz[i]!=lim))d[i]=-1;
 for(int i=0;i<210;i++)for(int j:child[i])if(d[i]>d[j]+1e-12)d[j]=d[i],best[j]=best[i];
 for(int h=0;h<252;h++)A[r][h]=min(210,best[h+210]);
 }
 copy(d+210,d+462,W[m][b]);return 0;
}
string name(int h){
 string s;for(int j=0;j<6;j++)s+=string(hands[h][j],49+j);return s.empty()?"-":s;
}
int roll(int h,mt19937 &rng){
 uniform_int_distribution<int> die(0,5);
 while(h<210)h=child[h][die(rng)];
 return h;
}

int n;
void sim(double ev){
 long long hist[375]={},raw[15]={},bonus=0,ya=0,ya6=0,tot=0,t2=0,held=0,six=0,full=0;
 #pragma omp parallel for reduction(+:hist[:375],raw[:15],bonus,ya,ya6,tot,t2,held,six,full)
 for(int batch=0;batch<10;batch++){
 mt19937 rng(24122026+batch);
 for(int t=0;t<n/10;t++){
 int m=32767,b=0,h=0,total=0;
 for(int u=0;u<15;u++){
 auto &a=act[m][bh[m][b]];
 if(!u)h=roll(0,rng);
 else{
 int k;
 if(rule=='R'||rule=='P'){
 double r=generate_canonical<double,53>(rng);
 int l=offset[h-210];while(l+1<offset[h-209]&&r>=weights[l])r-=weights[l++];
 k=src[l];
 }else{k=a[3][h-210];if(k==210)k=h;}
 held+=sz[k];six+=hands[k][5];full+=sz[k]==5;
 h=roll(k,rng);
 }
 for(int r=2;r;r--){
 int k=a[r][h-210];if(k==210)break;
 h=roll(k,rng);
 }
 int j=a[0][h-210],p=pts[j][h-210];total+=p;raw[j]+=p;
 if(j==14&&p)ya++,ya6+=hands[h][5]==5;
 if(j<6)b=min(63,b+p);
 m^=1<<j;
 }
 if(b==63)bonus++,total+=50;
 tot+=total;t2+=total*total;hist[total]++;
 }}
 double avg=1.*tot/n,sd=sqrt(1.*t2/n-avg*avg);
 cout<<rule<<","<<(rule=='P'?prob:lim)<<","<<ev<<","<<n<<","<<avg<<","<<sd<<","<<1.*held/n/14<<","<<1.*six/n/14<<","<<1.*full/n/14<<","<<1.*bonus/n<<","<<1.*ya/n<<","<<1.*ya6/n;
 for(int k:{300,320,340,350,360,374})cout<<","<<1.*accumulate(hist+k,hist+375,0LL)/n;
 for(int j=0;j<15;j++)cout<<","<<1.*raw[j]/n;
 cout<<endl;
}
#include "init.h"
fill(W[0][63],W[0][63]+252,50);
for(int i=0;i<462;i++)sz[i]=accumulate(hands[i].begin(),hands[i].end(),0);
for(int m=0;m<64;m++)for(int j=0;j<6;j++)if(m>>j&1)upper[m]+=5*(j+1);
for(int m=0;m<32768;m++)for(int b=0;b<=63;b++)bh[m][b]=(b+upper[m&63]<63?0:b);
cout<<setprecision(12);
while(cin>>rule>>prob>>n){
 lim=round(prob);
 if(rule=='P'||rule=='R')prep();

 double start=0;
 for(int k=1;k<=15;k++){
 #pragma omp parallel for schedule(dynamic,8)
 for(int m=1;m<=32767;m++)if(__builtin_popcount(m)==k)for(int b=0;b<=63;b++)if(ok[63^(m&63)][b]&&bh[m][b]==b){
 double x=solve(m,b);if(m==32767)start=x;
 }
 }
 sim(start);
}
}
