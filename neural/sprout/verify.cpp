#include "model.h"
#include "Vchip.h"
int main(int argc,char**argv){
 setup();Model p;p.load(argv[1]);mt19937 rng(3097);Vchip dut;
 auto tick=[&](){dut.clk=0;dut.eval();dut.clk=1;dut.eval();};
 dut.rst=1;tick();dut.rst=0;long cycles=0;
 int N=atoi(argv[2]);
 for(int z=0;z<N;z++){
 int m=z%4?1+rng()%32767:32767,upper=z%4?rng()%106:0,k=z%3,j=210+rng()%252;
 vector<int> hand;for(int i=1;i<=6;i++)for(int t=0;t<a[j][i-1];t++)hand.push_back(i);shuffle(hand.begin(),hand.end(),rng);
 int raw=0;for(int i=0;i<5;i++)raw|=hand[i]<<(3*i);
 dut.m=m;dut.upper=upper;dut.rolls=k;dut.dice=raw;
 auto id=[&](int ac){
 if(ac>=32)return ids[j][ac-32];
 D d={};for(int i=0;i<5;i++)if(ac>>i&1)d[hand[i]-1]++;return idx.at(d)+210*(k-1);};
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),best=-500000000,chosen=-1;
 for(int i=0;i<n;i++){int v=p.value(bits(m,max(0,63-upper),ix[i]))+int(y[i])*512;if(v>best)best=v,chosen=ix[i];}
 dut.start=1;tick();dut.start=0;
 int t=0;while(!dut.done&&t<4100000){tick();t++;}
 if(!dut.done||dut.choice==31||dut.choice>46||id(dut.choice)!=chosen||int(dut.winner<<2)>>2!=best){
 cerr<<"mismatch "<<z<<" ix="<<chosen<<" score="<<best<<" vs "<<int(dut.choice)<<" "<<(int(dut.winner<<2)>>2)<<" cycles="<<t<<endl;return 1;}
 cycles+=t;}
 cout<<"chip PASS "<<N<<" cycles "<<cycles<<endl;
}
