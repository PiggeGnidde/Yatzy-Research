#include<bits/stdc++.h>
using namespace std;
struct Dice{
 int c[7]={},p[15]={},hi=0,lo=0,t=0,mask=0;
 void init(){
 for(int i=1;i<=6;i++){
 int n=c[i]; p[i-1]=i*n;p[13]+=i*n;
 if(n)mask|=1<<i;
 if(n>=2)lo=hi,hi=i;
 if(n>=3)t=i;
 if(n>=4)p[9]=4*i;
 if(n==5)p[14]=50;
 }
 p[6]=2*hi;p[7]=lo?2*(lo+hi):0;p[8]=3*t;
 p[10]=mask==62?15:0;p[11]=mask==124?20:0;p[12]=t&&lo?p[13]:0;
 }
} D[7776];
int cost[]={0,0,0,0,0,0,10,13,11,5,0,2,10,21,2};
int sum[64],high[64],cnt[32768];
int experiment=0;
struct State{
 int m=32767,b=0;
 bool open(int j){return (m>>j)&1;}
 int pick(Dice &d){
 int best=-1000,res=-1,u=m&63,bal=b+3*sum[u]-63;
 for(int z=m;z;z&=z-1){
 int j=__builtin_ctz(z),v=d.p[j]-cost[j];
 if(j<6){
 int x=j+1,delta=d.p[j]-3*x;
 v=4+delta;
 if(b<63&&b+5*sum[u]>=63){
 if(delta>0)v+=2*delta;
 if(delta<0&&bal+delta<0)v-=10;
 if(cnt[u]==1)v+=b+d.p[j]>=63?5:-25;
 }
 }else if(j==14&&!d.p[j])v+=cnt[m]<=4?3:0;
 if(v>best)best=v,res=j;
 }
 return res;
 }
 int keep(Dice &d,int r){
 int u=m&63,a=d.hi,l=d.lo,t=d.t,s=d.mask;
 if(cnt[m]==1){
 if(u)return 2*u;
 if(open(13))return s&(r==2?96:112);
 if(open(10)||open(11))return 128+(s&(open(10)?62:124));
 if(open(14))return 1<<(t?t:a?a:high[s/2]);
 }
 if((open(14)&&d.p[14])||(open(11)&&d.p[11])||(open(10)&&d.p[10]))return 126;
 if(open(12)&&d.p[12]>=21)return 126;
 if((experiment==1||(experiment==4&&r==2))&&open(12)&&t&&d.c[t]==3&&!l)return (1<<t)|(1<<high[(s^(1<<t))/2]);
 if(t&&(open(t-1)||open(14)||(open(9)&&t>=4)))return 1<<t;
 if(open(12)&&d.p[12])return 126;
 if(open(7)&&d.p[7]==22)return 126;
 if(a&&open(a-1))return 1<<a;
 if(l&&open(l-1))return 1<<l;
 if(l&&open(12))return (1<<a)|(1<<l);
 if(open(11)&&__builtin_popcount(s&124)>=4)return 128+(s&124);
 if(open(10)&&__builtin_popcount(s&62)>=4)return 128+(s&62);
 if(a==6&&(open(14)||open(12)||open(9)))return 64;
 int v=s&(2*u);
 if(v)return 1<<high[v/2];
 if((open(13)||open(6)||open(7)||open(8))&&(s&96)==96)return 96;
 if(a>=4&&(open(14)||open(12)||open(9)))return 1<<a;
 if(open(11)&&__builtin_popcount(s&124)>=3)return 128+(s&124);
 if(open(10)&&__builtin_popcount(s&62)>=3)return 128+(s&62);
 if(a&&open(14))return 1<<a;
 return s&(r==2?96:112);
 }
};
void setup(){
 for(int i=0;i<7776;i++){int v=i;for(int k=0;k<5;k++)D[i].c[v%6+1]++,v/=6;D[i].init();}
 for(int i=0;i<32768;i++)cnt[i]=__builtin_popcount(i);
 for(int i=0;i<64;i++)for(int j=1;j<=6;j++)if(i>>(j-1)&1)sum[i]+=j,high[i]=j;
}

void draw(int &i,int k,int z){
 int y=i,mul=1;
 for(int j=0;j<5;j++,mul*=6){int x=y%6;y/=6;if(k>>(x+1)&1){if(k&128)k^=1<<(x+1);}else{i+=(z%6-x)*mul;z/=6;}}
}
struct Stats{
 long long n=0,s=0,s2=0,bonus=0,yat=0,t300=0,h[375]={},cats[15]={};
 void add(int v,State &a,int *p){
 n++;s+=v;s2+=v*v;h[v]++;bonus+=a.b>=63;yat+=p[14]>0;t300+=v>=300;for(int j=0;j<15;j++)cats[j]+=p[j];
 }
 int quant(double q){int x=0;for(int i=0;i<=374;i++)if((x+=h[i])>=n*q)return i;return -1;}
 void show(){double avg=s*1./n;cout<<fixed<<setprecision(6)<<n<<" avg "<<avg<<" sd "<<sqrt(s2*1./n-avg*avg)<<" bonus "<<bonus<<" yatzy "<<yat<<" 300+ "<<t300<<" q "<<quant(.1)<<" "<<quant(.5)<<" "<<quant(.9)<<endl;for(auto v:cats)cout<<v*1./n<<" ";cout<<endl;}
};
int N=20000;vector<array<unsigned short,45>> rolls;
void seed(int x){
 mt19937 gen(x);rolls.resize(N);
 for(auto &game:rolls)for(auto &z:game){unsigned v;do{v=gen();}while(v>=4294967296ULL/7776*7776);z=v%7776;}
}
int results[1000000];
Stats run(){
 Stats st;
 for(auto &game:rolls){
 State a;int total=0,p[15]={};
 for(int g=0;g<45;g+=3){
 int i=game[g];
 for(int r=2;r>0;r--){int k=a.keep(D[i],r);if(k==126)break;draw(i,k,game[g+3-r]);}
 int j=a.pick(D[i]);int v=D[i].p[j];p[j]=v;total+=v;if(j<6)a.b+=v;a.m^=1<<j;
 }
 results[st.n]=total+50*(a.b>=63);
 st.add(total+50*(a.b>=63),a,p);
 }
 return st;
}
int main(int argc,char**argv){
 setup();N=argc>1?atoi(argv[1]):1000000;if(N<1||N>1000000)return 1;
 seed(argc>2?atoi(argv[2]):20261223);
 auto st=run();st.show();
 ofstream csv("histogram.csv");csv<<"score,games\n";for(int i=0;i<375;i++)csv<<i<<","<<st.h[i]<<"\n";
 vector<int> ref(results,results+N);
 for(experiment=1;experiment<=4;experiment++){
 cost[13]=experiment==2?17:experiment==3?24:21;
 auto z=run();double s=0,q=0;
 for(int i=0;i<N;i++){double d=results[i]-ref[i];s+=d;q+=d*d;}
 cout<<"Control "<<experiment<<" mean "<<z.s*1./N<<" paired difference "<<s/N<<" CI halfwidth "<<1.96*sqrt((q-s*s/N)/(N*(N-1.)))<<endl;
 }
}
