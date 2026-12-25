#include "policy.h"
int main(int argc,char**argv){
 precision=11;prepare();cap=atoi(argv[1]);samples=atoi(argv[2]);Policy p;p.load("12-26-12");
 for(int m:{32767,16384,16385,12,120,350,4096,23,37,48,101}){
 p.reset(m,63);long low=50000000;int id=0;
 for(int j=210;j<462;j++){int best;int u=p.choose(m,63,j,1,best);
 if(p.slow&&u!=p.basechoice&&p.cycles<low)low=p.cycles,id=j;}
 if(id)cout<<m<<" "<<id<<" "<<low<<endl;}}
