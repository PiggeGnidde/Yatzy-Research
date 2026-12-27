#include "Vhelper.h"
#include <iostream>
using namespace std;
int main(){Vhelper v;auto tick=[&]{v.clk=0;v.eval();v.clk=1;v.eval();};v.rst=1;tick();v.rst=0;
 int raw,m,u,k,mode,p,w,n=0,bad=0;
 while(cin>>raw>>m>>u>>k>>mode>>p>>w){
 v.dice=raw;v.m=m;v.upper=u;v.rolls=k;v.enable=mode&3;v.start=1;tick();v.start=0;
 int maxu=u;for(int f=1;f<=6;f++)if((m>>(f-1))&1)maxu+=5*f;
 bool on=__builtin_popcount(m)<=4&&(u>=63||maxu<63||__builtin_popcount(m&63)<=2)&&(mode&(k?2:1));
 for(int t=0;t<(on?150000:1200)&&!v.valid;t++)tick();
 if(on!=v.valid||(on&&v.answer!=p)){cout<<"FAIL "<<n<<" "<<raw<<" "<<m<<" "<<u<<" "<<k<<" "<<mode<<" got "<<int(v.answer)<<" expected "<<p<<" valid "<<int(v.valid)<<endl;++bad;}n++;}
 cout<<(bad?"FAIL ":"PASS ")<<n<<" cases, errors "<<bad<<endl;return bad>0;}
