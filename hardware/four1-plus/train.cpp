#include "common.h"
struct Entry{int m,r,code,j,v;float q;};
int main(int argc,char**argv){
 prepare();
 int n=atoi(argv[1]);
 #pragma omp parallel for schedule(dynamic,32)
 for(int g=0;g<n;g++){
 Tape tape(3019920+g);int m=32767,r=63;Entry logs[46*45];int cnt=0;
 for(int i=0;i<15;i++){
 float t[465];teach(m,r,t);int j=0;
 for(int k=2;k>=0;k--){
 j=nextj(j,tape.dice[i][2-k]);
 int ix[48],v[48],b=0;float y[48];int l=actions(m,j,k,ix,y);
 for(int z=0;z<l;z++){v[z]=val(m,r,j,ix[z]);if(v[z]>v[b]||(v[z]==v[b]&&ranker(ix[z])<ranker(ix[b])))b=z;}
 for(int z=0;z<l;z++)if(v[z]>=v[b]-2500)logs[cnt++]={m,r,ix[z]+k*512,j,v[z],t[ix[z]]+y[z]};
 logs[cnt-1].code|=4096;
 int h=ix[b];if(h<420)j=h%210;else{int f=idrow(h);m^=1<<f;if(f<6)r=max(0,r-score[f][j]);break;}
 }}
 #pragma omp critical
 fwrite(logs,sizeof(Entry),cnt,stdout);
 }}
