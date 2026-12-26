#include "model.h"
#include "Vchip.h"
int main(int argc,char**argv){
 setup();Mono p;p.load(argv[1]);Vchip v;auto tick=[&](){v.clk=0;v.eval();v.clk=1;v.eval();};
 mt19937 gen(24217);v.rst=1;tick();v.rst=0;
 int N=atoi(argv[2]);
 for(int z=0;z<N;z++){
 int m=z%7?1+gen()%32767:32767,upper=gen()%106,k=z%3,j=210+gen()%252;
 int raw=0;vector<int>d;for(int f=0;f<6;f++)for(int l=0;l<a[j][f];l++)d.push_back(f+1);shuffle(d.begin(),d.end(),gen);
 for(int u:d)raw=8*raw+u;
 auto ans=choose(p,m,max(0,63-upper),j,k,raw);
 v.m=m;v.upper=upper;v.rolls=k;v.dice=raw;v.start=1;tick();v.start=0;
 int count=0,target=(k?46:15)*(p.H*p.T*(8*p.H+45)+8*p.H);
 while(!v.done&&count<=target){tick();count++;}
 int val=int(v.winner<<11)>>11;
 if(count!=target||!v.done||v.choice!=ans.action||val!=ans.score){
 cerr<<z<<" "<<m<<" "<<k<<" "<<raw<<" "<<upper<<" cycles "<<count<<" "<<target<<" action "<<int(v.choice)<<" "<<ans.action<<" value "<<val<<" "<<ans.score<<endl;return 1;}
 }
 cout<<"PASS "<<N<<" decisions, max clocks "<<46*(p.H*p.T*(8*p.H+45)+8*p.H)<<endl;}

