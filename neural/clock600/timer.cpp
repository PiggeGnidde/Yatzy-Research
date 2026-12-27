#include "probe.h"
#include "Vchip.h"
int main(int argc,char**argv){
 precision=11;cap=2048;samples=5;prepare();Policy p;p.load("12-26-12");Vchip dut;
 auto tick=[&](){dut.clk=0;dut.eval();dut.clk=1;dut.eval();};
 dut.rst=1;tick();dut.rst=0;
 for(int k:{0,2,1}){
 int m=k==1?8192:32767,r=63,j=214;
 int raw=0;for(int f=0;f<6;f++)for(int t=0;t<a[j][f];t++)raw=8*raw+f+1;
 dut.m=m;dut.upper=0;dut.rolls=k;dut.dice=raw;
 int hi;p.reset(m,r);int id=p.choose(m,r,j,k,hi);
 long c=p.cycles;
 if(k==1)c=31616+28+16806L*(31615+28)+31*4+24*80;
 dut.start=1;tick();dut.start=0;
 long t=0;while(!dut.done&&t<=c){tick();t++;}
 int got=dut.choice>=32?ids[j][dut.choice-32]:-1;
 if(got<0){D hand={};for(int l=0;l<5;l++)if(dut.choice>>l&1)hand[((raw>>(3*l))&7)-1]++;got=idx.at(hand)+210*(k-1);}
 cout<<k<<" "<<c<<" "<<t<<" "<<id<<" "<<got<<" "<<hi<<" "<<int(dut.winner)<<endl;
 if(!dut.done||t!=c||id!=got||hi!=dut.winner)return 1;
 }
 cout<<"PASS"<<endl;}
