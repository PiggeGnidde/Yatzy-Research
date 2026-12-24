#include "red/game.h"
using namespace std;
#define DECL(name) int name(int,int,int,int,const int*,int,double);
DECL(red1) DECL(blue1)
#ifdef FINAL
DECL(red2) DECL(blue2)
#endif
using Bot=decltype(&red1);
struct Game {
 int s[4],w,flag=0;
};
struct Run{
 Bot a,b;string name;long long wins=0,ties=0,b0=0,both=0,par=0,vol=0,forced=0,fp=0,vol2=0,by=0;
 map<array<int,4>,int> counts;
 Game play(int tape[4][3][5],double u[4][3],bool publish){
 int A=102,B=100,ma=3,mb=12;Game g{};
 for(int t=0;t<4;t++){
 int &m=t%2?ma:mb;
 int d[5];copy_n(tape[t][0],5,d);
 for(int r=2;r>=0;r--){
 int x=(t%2?a:b)(t,m,A,B,d,r,u[t][2-r]);
 if(x>=33){if(x>63||!r){cerr<<name<<" "<<t<<" "<<A<<" "<<B<<" "<<m<<" "<<r<<" "<<u[t][2-r]<<" "<<x<<" ";for(int y:d)cerr<<y;cerr<<endl;abort();}for(int i=0;i<5;i++)if(x>>i&1)d[i]=tape[t][3-r][i];continue;}
 assert(x>=0&&x<4&&(m>>x&1));
 int p=value(x,d);g.s[t]=p;m^=1<<x;
 if(t==0&&!p){b0++;by+=x==3;}
 if(t==1&&B==100&&!p){
 both++;par+=x==1;
 int alt=value(1-x,d);
 if(alt){vol++;vol2+=alt==2;}else{forced++;fp+=x==1;}
 }
 (t%2?A:B)+=p;break;
 }}
 g.w=(A>B)*2+(A==B);wins+=A>B;ties+=A==B;
 if(publish)counts[{g.s[0],g.s[1],g.s[2],g.s[3]}]++;
 return g;
 }
 void show(int n,bool publish){
 cout<<name<<","<<n<<","<<wins<<","<<ties<<","<<n-wins-ties<<","<<setprecision(10)<<(wins+.5*ties)/n<<","<<b0<<","<<by<<","<<both<<","<<par<<","<<vol<<","<<vol2<<","<<forced<<","<<fp<<"\n";
 if(publish){
 ofstream out(name+".csv");out<<"B1,A1,B2,A2,count\n";
 for(auto [s,c]:counts)out<<s[0]<<","<<s[1]<<","<<s[2]<<","<<s[3]<<","<<c<<"\n";
 }}
};
int main(){
#ifdef FINAL
 int n=500000;mt19937_64 rng(2026122402);
 vector<Run> runs={{red1,blue1,"R1B1"},{blue1,red1,"B1R1"},{red2,blue1,"R2B1"},{blue1,red2,"B1R2"},{red1,blue2,"R1B2"},{blue2,red1,"B2R1"},{red2,blue2,"R2B2"},{blue2,red2,"B2R2"}};
#else
 int n=100000;mt19937_64 rng(2026122401);
 vector<Run> runs={{red1,blue1,"R1B1"},{blue1,red1,"B1R1"}};
#endif
 int tape[4][3][5];double u[4][3];long long sum[8]={},sq[8]={},changed[8]={};
 for(int i=0;i<n;i++){
 for(auto &t:tape)for(auto &r:t)for(int &x:r)x=uniform_int_distribution<int>(1,6)(rng);
 for(auto &t:u)for(double &x:t)x=generate_canonical<double,53>(rng);
 int ref[2];
 static double moments=0;
 for(int j=0;j<int(runs.size());j++){
 auto g=runs[j].play(tape,u,n==100000);
 if(j<2)ref[j]=g.w;
 if(j==1){moments+=pow((ref[0]-ref[1])*.25,2);if(i==n-1){double e=(runs[0].wins+.5*runs[0].ties-runs[1].wins-.5*runs[1].ties)*.5/n;cerr<<"Red1 mean "<<setprecision(10)<<.5+e<<" paired SE "<<sqrt((moments/n-e*e)/(n-1))<<endl;}}
 int delta=g.w-ref[j%2];sum[j]+=delta;sq[j]+=delta*delta;changed[j]+=delta!=0;
 }}
 cout<<"A_vs_B,n,Awin,tie,Bwin,Avalue,Bzero,BzeroUsedY,bothZero,AkeptPair,voluntaryZero,declinedTwo,forcedZero,forcedKeptPair\n";
 for(auto &run:runs)run.show(n,n==100000);
 for(int j=2;j<int(runs.size());j++){
 double d=.5*sum[j]/n;
 cerr<<runs[j].name<<" changed "<<changed[j]<<" deltaA "<<d<<" SE "<<sqrt((.25*sq[j]/n-d*d)/(n-1))<<"\n";
 }
}
