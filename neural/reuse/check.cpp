#include "loop3.h"
#include "Vchip.h"
int main(int argc,char**argv){
 precision=argc>9?atoi(argv[9]):11;cap=atoi(argv[3]);samples=atoi(argv[4]);prepare();Policy p;p.load("12-26-12");p.program(atoi(argv[1]));if(getenv("DIRECT"))fill(p.code+7,p.code+15,0);p.fast=getenv("SKIP");mt19937 rng(3097);Vchip dut;
 auto tick=[&](){dut.clk=0;dut.eval();dut.clk=1;dut.eval();};
 dut.rst=1;tick();dut.rst=0;long cycles=0;
 int attempts=0;int N=atoi(argv[2]);Fix tree;tree.load(argv[5]);
 for(int z=0;z<N;z++){
 assert(++attempts<50000);int m=1+rng()%32767,upper=rng()%106,k=z%3,j=210+rng()%252;
 k=z>=N-2?1:0;if(z==5)m=1;if(z==6)m=96;if(z==7)m=32767;
 vector<int> hand;for(int i=1;i<=6;i++)for(int t=0;t<a[j][i-1];t++)hand.push_back(i);shuffle(hand.begin(),hand.end(),rng);
 int raw=0;for(int i=0;i<5;i++)raw|=hand[i]<<(3*i);
 dut.m=m;dut.upper=upper;dut.rolls=k;dut.dice=raw;
 auto id=[&](int ac){
 if(ac>=32)return ids[j][ac-32];
 D d={};for(int i=0;i<5;i++)if(ac>>i&1)d[hand[i]-1]++;return idx.at(d)+210*(k-1);};
 int best;p.reset(m,max(0,63-upper));int chosen=p.choose(m,max(0,63-upper),j,k,best);
 
 PairChoice pair(p,m,j);int orig=chosen;
 if(chosen>=420){int l=tree.apply(pair,m,max(0,63-upper),j,best);chosen=ids[j][l];p.cycles+=cost(pair.n,tree.a.size());}
 bool flip=orig!=chosen;
 if(z<4&&!flip){--z;continue;}
 if(k&&(p.cycles>2700000||(z==N-1)!=(orig>=420))){--z;continue;}
   dut.start=1;tick();dut.start=0;
 long t=0;while(!dut.done&&t<40000000000L){tick();t++;}
 if(t!=p.cycles||!dut.done||dut.choice==31||dut.choice>46||id(dut.choice)!=chosen||int(dut.winner<<2)>>2!=best){
 cerr<<"mismatch "<<z<<" ix="<<chosen<<" score="<<best<<" vs "<<int(dut.choice)<<" "<<(int(dut.winner<<2)>>2)<<" cycles="<<t<<" expected="<<p.cycles<<endl;return 1;}
 cycles+=t;cout<<z<<" "<<k<<" "<<m<<" "<<chosen<<" "<<flip<<" "<<best<<" "<<t<<endl;}
 cout<<"chip PASS "<<N<<" cycles "<<cycles<<endl;
}
