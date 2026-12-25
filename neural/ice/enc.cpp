#include "Vboth.h"
#include <random>
#include <cstdio>
int main(){
 Vboth v;std::mt19937 rng(8166);
 for(int i=0;i<20000;i++){
 v.dice=0;for(int t=0;t<5;t++)v.dice=8*v.dice+1+rng()%6;
 v.m=1+rng()%32767;v.upper=rng()%106;v.rolls=1+rng()%2;
 v.action=i%46+(i%46>=31);if(v.action>=32){v.m|=1<<(v.action-32);v.rolls=rng()%3;}
 for(int phase=0;phase<15;phase++)for(int k=0;k<10;k++){v.slot=phase*16+k;v.clk=0;v.eval();v.clk=1;v.eval();}
 v.slot=240;v.clk=0;
 for(int k=0;k<64;k++){v.index=k;v.eval();if(v.mismatch){printf("FAIL %d %d %d %d %d %d %d %d\n",i,k,v.action,v.m,v.upper,v.dice,v.a,v.b);return 1;}}
 }
 puts("PASS 20000 actions x 64 features + prior, correction, rank key");}
