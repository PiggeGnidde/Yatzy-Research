#include "Vtop.h"
#include <iostream>
int main(){
 Vtop v;auto tick=[&]{v.clk=0;v.eval();v.clk=1;v.eval();};
 v.rst=1;tick();v.rst=0;
 for(int enabled:{0,1,0}){
 v.dice=26270;v.m=4360;v.upper=64;v.rolls=0;v.enable=enabled;
 v.start=1;tick();v.start=0;
 int n=0;while(!v.done&&n<500000){tick();++n;}
 std::cout<<enabled<<" "<<int(v.choice)<<" "<<int(v.overridden)<<" "<<n<<std::endl;
 if(!v.done||v.choice!=(enabled?44:35)||v.overridden!=enabled||n!=3*157233+24)return 1;
 }}
