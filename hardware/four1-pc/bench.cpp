#include "Vchip.h"
#include "verilated_vcd_c.h"
#include <iostream>
int main(){
 Verilated::traceEverOn(true);
 Vchip v; VerilatedVcdC trace; v.trace(&trace,4);trace.open("start.vcd");
 unsigned long t=0;
 auto half=[&](int level){v.clk=level;v.eval();if(t<40000)trace.dump(t);t+=20;};
 auto tick=[&](){half(0);half(1);};
 v.dice=6518;v.upper=33;v.m=1;v.rolls=0;v.start=0;
 v.rst=1;tick();v.rst=0;v.start=1;tick();v.start=0;
 int n=0;while(!v.done&&n<160000){tick();++n;}
 trace.close();int value=(int(v.winner)<<8)>>8;
 std::cout<<"choice="<<int(v.choice)<<" winner="<<value<<" clocks="<<n<<std::endl;
 return !(v.done&&v.choice==32&&value==-710&&n==157261);
}
