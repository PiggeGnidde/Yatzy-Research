#include "policy.h"
int main(){precision=11;cap=16;firstcap=8;samples=216;prepare();Policy p;p.load("12-26-12");for(int m=1;m<32768;m*=2){p.reset(m,63);for(int j=210;j<462;j++){int hi;int u=p.choose(m,63,j,1,hi);if(p.slow&&u<7&&p.cycles<15000000){cout<<m<<" "<<j<<" "<<u<<" "<<p.cycles<<endl;return 0;}}}}
