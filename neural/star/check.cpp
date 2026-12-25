#define main run_sim
#include "sim.cpp"
#undef main
#include "Vchip.h"
int main(int argc,char**argv){
 beginGame();readGP("four");config(101212);drop=4;
 Vchip v;auto tick=[&](){v.clk=0;v.eval();v.clk=1;v.eval();};
 v.rst=1;tick();v.rst=0;
 int b=string(argv[1])!="cpu",width=atoi(argv[2]);GenNet net;
 if(b)net.load(argv[1]);else{
 ifstream f("goldweights");for(int j=0;j<23;j++)for(int i=0;i<64;i++)f>>net.A[i][j];
 for(int j=0;j<21;j++)for(int i=0;i<23;i++)f>>net.B[i][j];for(int&z:net.C)f>>z;assert(f);}
 Program p;
 int count=atoi(argv[3]);
 for(int z=0;z<count;z++){
 int m=1<<((z*7)%15);if(z==2)m=3;if(z==15)m=32767;
 int j=210+(z*37+122)%252,r=z*11%64;
 int raw=0;for(int f=0;f<6;f++)for(int i=0;i<a[j][f];i++)raw=8*raw+f+1;
 int k=z==15?2:0;
 v.dice=raw;v.m=m;v.upper=63-r;v.rolls=k;v.start=1;tick();v.start=0;
 int n=__builtin_popcount(m),t=(n+(k?31:0))*(153+31416*(7*21/width+(b?4:0))+(b?0:16*64*23*21))+2*(15-n),ticks=0;
 while(!v.done&&ticks<=t){tick();ticks++;}
 p.reset(m,r);int ix[48];float y[48];int na=actions(m,j,k,ix,y),best=-1000000,chosen=0;
 for(int i=0;i<na;i++){int u=ix[i],val=net.eval(p,u)+int(y[i])*1024;if(val>best)best=val,chosen=u;}
 D kept={};for(int i=0;i<5;i++)if(v.choice>>i&1)kept[((raw>>(3*i))&7)-1]++;
 int got=v.choice>=32?ids[j][v.choice-32]:210*(k-1)+idx.at(kept);
 int val=int(v.winner<<8)>>8;
 cout<<z<<" "<<ticks<<" "<<t<<" "<<got<<" "<<chosen<<" "<<val<<" "<<best<<endl;
 if(!v.done||ticks!=t||got!=chosen||val!=best)return 1;
 }
 cout<<"PASS"<<endl;}
