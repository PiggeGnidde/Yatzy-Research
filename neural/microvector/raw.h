#include "teach.h"
constexpr int F=45;
void inputs(int m,int r,int j,int u,int *x){
 fill(x,x+F,0);
 for(int i=0;i<15;i++)x[i]=m>>i&1;
 for(int i=0;i<6;i++)x[15+i]=r>>i&1;
 x[21]=u>=210&&u<420;
 x[22]=u>=420;
 if(u>=420)x[23+(u<456?(u-420)/6:u-450)]=1;
 for(int i=0;i<6;i++)x[38+i]=a[u<420?u%210:j][i];
 x[44]=1;
}

