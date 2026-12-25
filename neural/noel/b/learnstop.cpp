#include "policy.h"
int main(int argc,char**argv){
 setup();readV();load(argv[1]);mt19937 rng(1735);double gain[128]={},sum2[128]={};int n[128]={};
 for(int g=0;g<16000;g++){
 int m=32767,r=63;
 for(int d=0;d<15;d++){int j=roll(0,rng);float t[465]={};teach(m,r,t);
 for(int k=2;k>=0;k--){
 budget=1;int u=play(m,r,j,k);budget=5;int v=play(m,r,j,k);
 if(k){int id=64*(k-1);for(int i=0;i<6;i++)id+=(a[u<210?u:j][i]>0)<<i;
 auto value=[&](int w){return w<210?t[210*(k-1)+w]:t[ids[j][w-210]]+score[w-210][j];};
 double change=value(u)-value(v);gain[id]+=change;sum2[id]+=change*change;n[id]++;}
 if(v<210)j=roll(v,rng);else{int i=v-210;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}
 }}}
 for(int i=0;i<128;i++)cout<<i<<" "<<n[i]<<" "<<gain[i]<<" "<<sum2[i]<<" "<<(n[i]&&gain[i]+.002*n[i]>sqrt(sum2[i]))<<endl;
}
