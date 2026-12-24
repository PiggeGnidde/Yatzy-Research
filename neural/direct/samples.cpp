#include "teach.h"
int main(){setup();readV();vector<State> s(1500000);
#pragma omp parallel for schedule(static)
for(int g=0;g<100000;g++){
 mt19937 rng(g+352);int m=32767,r=63;float t[O]={};double loss=0;
 for(int d=0;d<15;d++){int j=roll(0,rng);s[g*15+d]={(unsigned short)m,(unsigned char)r,0};teach(m,r,t);
 for(int k=2;k>=0;k--){int u=pick(m,j,k,t,t,&loss,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }}
 fwrite(s.data(),sizeof(State),s.size(),fopen("data","wb"));}
