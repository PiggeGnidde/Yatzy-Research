#include "policy.h"
#include "Vchip.h"
int main(int argc,char**argv){
 precision=11;cap=atoi(argv[3]);samples=atoi(argv[4]);prepare();Policy p;p.load(argv[1]);mt19937 rng(3097);Vchip dut;
 auto tick=[&](){dut.clk=0;dut.eval();dut.clk=1;dut.eval();};
 dut.rst=1;tick();dut.rst=0;long cycles=0;
 int N=atoi(argv[2]);
 for(int z=0;z<N;z++){
 int m=z%4?1+rng()%32767:32767,upper=z%4?rng()%106:0,k=z%3,j=210+rng()%252;
 if(argc>5){k=1;m=atoi(argv[5]);} 
 if(argc>6)j=atoi(argv[6]);
 if(argc>7){upper=6;k=2;D hand0={0,4,0,0,0,1};j=idx.at(hand0);}
 vector<int> hand;for(int i=1;i<=6;i++)for(int t=0;t<a[j][i-1];t++)hand.push_back(i);shuffle(hand.begin(),hand.end(),rng);
 int raw=0;for(int i=0;i<5;i++)raw|=hand[i]<<(3*i);
 dut.m=m;dut.upper=upper;dut.rolls=k;dut.dice=raw;
 auto id=[&](int ac){
 if(ac>=32)return ids[j][ac-32];
 D d={};for(int i=0;i<5;i++)if(ac>>i&1)d[hand[i]-1]++;return idx.at(d)+210*(k-1);};
 int best;p.reset(m,max(0,63-upper));int chosen=p.choose(m,max(0,63-upper),j,k,best);
 dut.start=1;tick();dut.start=0;
 long t=0;while(!dut.done&&t<9000000000L){tick();t++;}
 p.cycles+=((k?31:0)+__builtin_popcount(m))*(p.rr[0].size()-12);if(t!=p.cycles||!dut.done||dut.choice==31||dut.choice>46||id(dut.choice)!=chosen||int(dut.winner<<2)>>2!=best){
 cerr<<"mismatch "<<z<<" ix="<<chosen<<" score="<<best<<" vs "<<int(dut.choice)<<" "<<(int(dut.winner<<2)>>2)<<" cycles="<<t<<" expected="<<p.cycles<<endl;return 1;}
 cycles+=t;cout<<z<<" "<<k<<" "<<m<<" "<<chosen<<" "<<best<<" "<<t<<endl;}
 cout<<"chip PASS "<<N<<" cycles "<<cycles<<endl;
}
