#include "policy.h"
int main(){precision=11;firstcap=8;cap=16;samples=5;prepare();initfix();Policy p;p.load("12-26-12");p.program(20);p.fast=true;
for(int k:{1,2})for(int level=0;level<2;level++){
 long low=LONG_MAX;string name;
 for(int m:{3,17,33,96,129,513,1536,16640,32767}){
 p.reset(m,63);p.intanchor(m,63);
 for(int j=210;j<462;j++){
 int hi,u=p.choose(m,63,j,k,hi);
 if(u>=420&&p.slow==level&&p.cycles<low){low=p.cycles;name=to_string(m)+" "+to_string(j)+" "+to_string(k)+" 8";}
 }}
 cout<<name<<" "<<low<<endl;}}
