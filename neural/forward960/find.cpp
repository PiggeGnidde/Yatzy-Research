#include "policy.h"
int main(int argc,char**argv){
 precision=11;firstcap=8;cap=16;samples=atoi(argv[2]);prepare();Policy p;p.load("12-26-12");p.program(atoi(argv[1]));p.fast=true;
 long best[3][6];for(auto &r:best)fill(r,r+6,LONG_MAX);mt19937 gen(33);
 for(int z=0;z<150;z++){
 int m=z<15?1<<z:1+gen()%32767;p.reset(m,63);
 for(int k:{1,2})for(int j=210;j<462;j++){
 int hi,u=p.choose(m,63,j,k,hi);
 int b=p.fallback?5:!p.slow?0:p.work<=30?1:p.work<=100?2:p.work<=251?3:4;
 if(p.cycles<best[k][b]){
 best[k][b]=p.cycles;cout<<k<<" "<<b<<" "<<m<<" "<<j<<" "<<u<<" "<<hi<<" "<<p.work<<" "<<p.cycles<<" "<<p.fallback<<endl;}
 }}}
