#include "later.h"
#include "Vchip.h"
#include "Vchip___024root.h"
int main(int argc,char**argv){
 precision=11;cap=2048;samples=5;prepare();Policy p;configure(p,"m015fff");Vchip dut;
 auto tick=[&](){dut.clk=0;dut.eval();dut.clk=1;dut.eval();};
 dut.rst=1;tick();dut.rst=0;
 int credit=2;mt19937 rng(1071);
 auto& q=*dut.rootp;
 for(int z=0;z<20;z++){
 int k=z%3,j=210+rng()%252,m=z<3?32767:1+rng()%32767,r=rng()%64;
 int raw,act,hi,prior=credit;p.reset(m,r);if(k==2)p.choose(m,r,j,k,hi);
 decide(p,j,k,credit,hi,rng,&raw,&act);
 dut.m=m;dut.upper=63-r;dut.rolls=k;dut.dice=raw;
 int rows=__builtin_popcount(m);
 long c=rows*31611+2*(15-rows)+(k==2?31*31611:0);
 long sweep=rows*31610+2*(15-rows);
 if(k==1)c+=(prior?9030L:16806L)*sweep+62+(prior?60:62)+24*(prior?75:80);
 dut.start=1;tick();dut.start=0;
 long t=0,bypass=0;
 while(!dut.done&&t<=c){
 dut.inject=0;if(k==1&&q.chip__DOT__i==83&&q.chip__DOT__inner&&q.chip__DOT__slot==0){
 int hand=0;
 for(int l=0;l<5;l++)hand=up[hand][(((q.chip__DOT__outer>>l&1)?raw:q.chip__DOT__draw)>>(3*l)&7)-1];
 if(bypass++%2048!=0){
 dut.inject=1;dut.supplied=p.stop[hand];t+=sweep-2;
 }
 }
 tick();t++;}
 cout<<z<<" "<<k<<" "<<c<<" "<<t<<" "<<act<<" "<<int(dut.choice)<<" "<<hi<<" "<<int(dut.winner)<<" "<<bypass<<" "<<int(q.chip__DOT__credit)<<endl;
 if(!dut.done||t!=c||act!=dut.choice||hi!=dut.winner||q.chip__DOT__credit!=credit)return 1;
 }
 cout<<"PASS"<<endl;}
