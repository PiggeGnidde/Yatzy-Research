#include "Vtop.h"
#include <iostream>
using namespace std;
int main(){Vtop v;auto tick=[&]{v.clk=0;v.eval();v.clk=1;v.eval();};v.rst=1;tick();v.rst=0;
 int raw,m,u,k,mode,p,w,n=0,bad=0;
 while(cin>>raw>>m>>u>>k>>mode>>p>>w){
 v.dice=raw;v.m=m;v.upper=u;v.rolls=k;v.mode=mode;v.start=1;tick();v.start=0;
 int t=0;while(!v.done&&t<7300000){tick();++t;}
 if(!v.done||v.choice!=p){cout<<"FAIL "<<n<<" "<<raw<<" "<<m<<" "<<u<<" "<<k<<" "<<mode<<" got "<<int(v.choice)<<" expected "<<p<<" "<<t<<endl;if(++bad>=6)return 1;}n++;}
 cout<<(bad?"FAIL ":"PASS ")<<n<<" cases, errors "<<bad<<endl;return bad>0;}
