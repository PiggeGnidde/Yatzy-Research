#include "gp.h"
#include "decide.h"
#ifdef ENC
#include "Vencoder.h"
#else
#include "Vchip.h"
#endif
int main(int argc,char**argv){
 config(atoi(argv[1]));mode=atoi(argv[2]);drop=atoi(argv[7]);beginGame();readGP(argv[5]);Program p;p.load("b6.bin");mt19937 rng(29221);
#ifdef ENC
 Vencoder dut;long checks=0;
#else
 Vchip dut;config(atoi(argv[1]));mode=atoi(argv[2]);drop=atoi(argv[7]);
 auto tick=[&](){dut.clk=0;dut.eval();dut.clk=1;dut.eval();};
 dut.rst=1;tick();dut.rst=0;long cycles=0;
#endif
 int N=atoi(argv[3]);
 int offset=argc>4?atoi(argv[4]):0;rng.discard(offset*10);for(int z=offset;z<N+offset;z++){
 int m=z<756?32767:1+rng()%32767,upper=z<756?0:rng()%106,k=z%3,j=z<756?210+z/3:210+rng()%252;
 vector<int> hand;for(int i=1;i<=6;i++)for(int t=0;t<a[j][i-1];t++)hand.push_back(i);shuffle(hand.begin(),hand.end(),rng);
 int raw=0;for(int i=0;i<5;i++)raw|=hand[i]<<(3*i);
 dut.m=m;dut.upper=upper;dut.rolls=k;dut.dice=raw;
 p.reset(m,max(0,63-upper));
 auto id=[&](int ac){
 if(ac>=32)return ids[j][ac-32];
 D d={};for(int i=0;i<5;i++)if(ac>>i&1)d[hand[i]-1]++;return idx.at(d)+210*(k-1);};
#ifdef ENC
 int ac=rng()%46;if(ac>=31||!k){ac=32+rng()%15;while(!(m>>(ac-32)&1))ac=32+rng()%15;}
 dut.action=ac;int ix=id(ac);int16_t d[256];int f[64];p.start(ix,d,f);
#ifdef SER
 #ifdef DIGIT
 for(int l=0;l<14;l++)for(int b=0;b<10;b++){dut.slot=l*16+b;dut.clk=0;dut.eval();dut.clk=1;dut.eval();}dut.slot=224;
#else
 for(int l=0;l<14;l++){dut.phase=l;dut.clk=0;dut.eval();dut.clk=1;dut.eval();}dut.phase=14;
#endif
#endif
 for(int i=0;i<64;i++){dut.index=i;dut.eval();int t=(int16_t)dut.feature;
 if(trim(t,10)!=f[i]){cerr<<z<<" ix "<<ix<<" m "<<m<<" upper "<<upper<<" i "<<i<<" got "<<t<<" expected "<<f[i]<<endl;return 1;}checks++;}
#ifdef MULTI
 if(-128*int(dut.correction)!=wild(bits(m,max(0,63-upper),ix)))abort();
#endif
 if((int(dut.prior<<8)>>8)!=(atoi(argv[6])==3?0:wild(bits(m,max(0,63-upper),ix)))+1024*(origin(ix)+(ac>=32?score[ac-32][j]:0)))abort();
#else
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),best=-1000000,chosen=-1;
 if(atoi(argv[6])==2){int again;chosen=ix[decide(p,n,ix,y,best,again)];if(again)cerr<<"refine "<<z<<endl;}else for(int i=0;i<n;i++){int v=(atoi(argv[6])?wild(bits(m,max(0,63-upper),ix[i])):p.value(ix[i]))+int(y[i])*1024;if(v>best)best=v,chosen=ix[i];}
 dut.start=1;tick();dut.start=0;
 int t=0;while(!dut.done&&t<22000000){tick();t++;}
 if(!dut.done||dut.choice==31||dut.choice>46||id(dut.choice)!=chosen||int(dut.winner<<8)>>8!=best){
 cerr<<"mismatch "<<z<<" ix="<<chosen<<" score="<<best<<" vs "<<int(dut.choice)<<" "<<(int(dut.winner<<8)>>8)<<" cycles="<<t<<endl;return 1;}
 cycles+=t;
#endif
 }
#ifdef ENC
 cout<<"encoder PASS "<<checks<<endl;
#else
 cout<<"chip PASS "<<N<<" cycles "<<cycles<<endl;
#endif
}
