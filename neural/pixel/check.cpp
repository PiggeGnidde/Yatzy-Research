#include "policy.h"
#include "Vchip.h"
int main(int argc,char**argv){
 precision=argc>9?atoi(argv[9]):11;cap=atoi(argv[3]);samples=atoi(argv[4]);prepare();if(fx)initfix();Policy p;p.load("12-26-12");p.calibration();p.program(atoi(argv[1]));if(getenv("DIRECT"))fill(p.code+7,p.code+15,0);p.fast=true;mt19937 rng(3097);Vchip dut;
 auto tick=[&](){dut.clk=0;dut.eval();dut.clk=1;dut.eval();};
 dut.rst=1;tick();dut.rst=0;long cycles=0;
 int N=atoi(argv[2]);
 for(int z=0;z<N;z++){
 int m=z%4?1+rng()%32767:32767,upper=z%4?rng()%106:0,k=z%3,j=210+rng()%252;
 if(argc>5){k=1;m=atoi(argv[5]);} 
 if(argc>6)j=atoi(argv[6]);
 if(argc>7){k=atoi(argv[7]);firstcap=atoi(argv[8]);}
 vector<int> hand;for(int i=1;i<=6;i++)for(int t=0;t<a[j][i-1];t++)hand.push_back(i);shuffle(hand.begin(),hand.end(),rng);
 int raw=0;for(int i=0;i<5;i++)raw|=hand[i]<<(3*i);
 dut.m=m;dut.upper=upper;dut.rolls=k;dut.dice=raw;
 auto id=[&](int ac){
 if(ac>=32)return ids[j][ac-32];
 D d={};for(int i=0;i<5;i++)if(ac>>i&1)d[hand[i]-1]++;return idx.at(d)+210*(k-1);};
 int best;p.reset(m,max(0,63-upper));if(fx)p.intanchor(m,max(0,63-upper));int chosen=p.choose(m,max(0,63-upper),j,k,best);
 if(getenv("DIRECT")){p.cycles=((k?31:0)+__builtin_popcount(m))*31616L+2*(15-__builtin_popcount(m))-371L*((k?31*18:0)+21*__builtin_popcount(m&63)+25*__builtin_popcount(m&32704));}
 dut.start=1;tick();dut.start=0;
 long t=0;while(!dut.done&&t<40000000000L){tick();t++;}
 if(t!=p.cycles||!dut.done||dut.choice==31||dut.choice>46||id(dut.choice)!=chosen||int(dut.winner<<2)>>2!=best){
 cerr<<"mismatch "<<z<<" ix="<<chosen<<" score="<<best<<" vs "<<int(dut.choice)<<" "<<(int(dut.winner<<2)>>2)<<" cycles="<<t<<" expected="<<p.cycles<<endl;return 1;}
 cycles+=t;cout<<z<<" "<<k<<" "<<m<<" "<<chosen<<" "<<best<<" "<<t<<endl;}
 cout<<"chip PASS "<<N<<" cycles "<<cycles<<endl;
}

