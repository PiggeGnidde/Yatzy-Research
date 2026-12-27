#include "teach.h"
#include "model.inc"
int countd[462],rankd[462],temp[6][6];
void prepare(){
 setup();readV();
 for(int i=0;i<462;i++){int s=0,b=0;for(int f=5;f>=0;f--){int c=a[i][f];countd[i]+=c;s+=c*(f+1);b=4*b+(c&3);if(c&&countd[i]==c)temp[f][c]=i;}
 rankd[i]=(countd[i]*1024+(countd[i]==4?s:b/4))&16383;}
}
int val(int m,int r,int j,int h){
 if(h<420)return neural(m,r,h%210,-1,h>=210);
 int i=h<456?(h-420)/6:h-450;
 return neural(m,r,j,i,false)+score[i][j]*1024;
}
int ranker(int h){return h<420?rankd[h%210]:8192+(h<456?(h-420)/6:h-450);}
int idrow(int h){return h<456?(h-420)/6:h-450;}
int nextj(int d,int *p){for(int i=countd[d];i<5;i++)d=up[d][p[i]];return d;}
struct Tape{int dice[15][3][5];Tape(int g){mt19937 rng(g);for(auto& t:dice)for(auto& d:t)for(auto& f:d)f=uniform_int_distribution<int>(0,5)(rng);}};
