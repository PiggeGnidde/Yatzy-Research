#include "Vchip.h"
#include <iostream>
#include <cstdlib>
#include <random>
int main(int argc,char**argv){
 Vchip v;auto tick=[&](){v.clk=0;v.eval();v.clk=1;v.eval();};
 v.rst=1;tick();v.rst=0;
 int z=atoi(argv[1]);std::mt19937 rnd(337+z);
 int m=z<3?32767:z<18?1<<(z-3):1+rnd()%32767, k=z<3?z:z<18?0:z%3;
 int d=0;for(int i=0;i<5;i++)d=d*8+(z==1?6:z==2?i+1:rnd()%6+1);
 v.dice=d;v.m=m;v.upper=z==1?63:z==2?0:rnd()%64;v.rolls=k;
 v.start=1;tick();v.start=0;
 int rows=__builtin_popcount(m),actions=rows+(k?31:0);
 int maxcyc=actions*(153+31416*atoi(argv[2]))+2*(15-rows);
 int t=0;while(!v.done&&t<=maxcyc){tick();t++;}
 std::cout<<z<<" "<<d<<" "<<m<<" "<<int(v.upper)<<" "<<k<<" "<<int(v.choice)<<" "<<(int(v.winner<<8)>>8)<<" "<<t-maxcyc<<std::endl;
 if(!v.done||t!=maxcyc)return 1;
}
