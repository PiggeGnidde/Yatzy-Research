#include "red/game.h"
using namespace std;
using History=array<int,30>;
using Player=int(int,int,const int*,int,int,const int*,double);
extern Player firstbot,secondbot;
Player *bot[]={firstbot,secondbot};
int tape[30][3][5];double u[30][3];
struct Probe{
 int tested=0,history=0,randomized=0;
};
Probe probes[2][15];
map<pair<int,int>,History> past;
int main(int argc,char**argv){
 assert(argc==4);
 int n=stoi(argv[1]);mt19937_64 rng(stoull(argv[2]));
 bool train=stoi(argv[3]);
 for(int game=0;game<n;game++){
 for(auto&t:tape)for(auto&r:t)for(int &x:r)x=uniform_int_distribution<int>(1,6)(rng);
 for(auto&t:u)for(double &x:t)x=generate_canonical<double,53>(rng);
 for(int side=0;side<2;side++){
 History tot;tot.fill(-1);
 int mask[2]={32767,32767},upper[2]={},score[2]={};
 for(int t=0;t<30;t++){
 int seat=t%2,id=side^seat;int d[5];copy_n(tape[t][0],5,d);
 for(int r=2;r>=0;r--){
 auto call=[&](const History &h,double z){return bot[id](mask[seat],upper[seat],d,r,seat,h.data(),z);};
 double z=u[t][r];int a=call(tot,z);
 if(!train&&game<3000&&t>=3&&r==2){
 auto key=make_pair(t,tot[t-1]);
 if(past.count(key)){
 History alt=tot;
 for(int k=t-1;k>=0;k-=2)alt[k]=past[key][k];
 if(alt!=tot){
 auto &p=probes[id][t/2];p.tested++;p.history+=call(alt,z)!=a;
 p.randomized+=call(tot,fmod(z+0.5,1.))!=a;
 }}
 past[key]=tot;
 }
 if(a>=33&&a<=63&&r){for(int i=0;i<5;i++)if(a>>i&1)d[i]=tape[t][3-r][i];continue;}
 if(a<0||a>=15||!(mask[seat]>>a&1)){cerr<<"illegal "<<game<<" "<<id<<" "<<t<<" "<<r<<" "<<a<<endl;abort();}
 int p=value(a,d);mask[seat]^=1<<a;
 if(a<6){if(upper[seat]<63&&upper[seat]+p>=63)score[seat]+=50;upper[seat]+=p;}
 tot[t]=score[seat]+=p;break;
 }
 }
 assert(!mask[0]&&!mask[1]);
 cout<<game<<","<<side;
 for(int k=train?0:28;k<30;k++)cout<<","<<tot[k];
 cout<<"\n";
 }}
 if(!train)for(int i=0;i<2;i++)for(int j=0;j<15;j++){
 auto p=probes[i][j];cerr<<i<<","<<j+1<<","<<p.tested<<","<<p.history<<","<<p.randomized<<"\n";
 }
}
