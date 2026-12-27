#define TRAIN
#include "game.cpp"
#include "Vchip.h"
int main(){init();Vchip v;auto tick=[&](){v.clk=0;v.eval();v.clk=1;v.eval();};v.rst=1;tick();v.rst=0;
ifstream in("elf/dalu1tiny/test.log");
for(int z=0;z<4;z++){
 int m=1<<((z*7)%15);if(z==2)m=3;
 int j=210+(z*37+122)%252,r=z*11%64;
 int raw=0;for(int f=0;f<6;f++)for(int i=0;i<a[j][f];i++)raw=8*raw+f+1;
 v.dice=raw;v.m=m;v.upper=63-r;v.rolls=0;v.start=1;tick();v.start=0;
 int i,t,t2,got0,expected,v0,want;in>>i>>t>>t2>>got0>>expected>>v0>>want;assert(in&&i==z);
 int ticks=0;while(!v.done&&ticks<=t){tick();ticks++;}
 int got=v.choice<38?420+6*(v.choice-32)+a[j][(v.choice-32+60)%6]:450+v.choice-32;
 int val=int(v.winner<<8)>>8;
 cout<<z<<" "<<ticks<<" "<<got<<" "<<val<<endl;
 if(!v.done||ticks!=t||got!=expected||val!=want)return 1;
}
cout<<"PASS"<<endl;}
