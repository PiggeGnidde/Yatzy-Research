#define HUMAN
#include "model.h"
int level[512];W w={};
int changed[21][2],different[21][2];
int act(int i,int m,int b,int r){
 F q=baseline(i,m,r),add[21]={};
 features(i,m,b,r,[&](int f,int a,int v){int j=f+(r?H:0);if(w[j])add[level[j]][a]+=w[j]*v;});
 int k[16];options(i,m,k);
 int ids[21],action=0;
 for(int l=1;l<=20;l++){
 for(int a=0;a<16;a++)q[a]+=add[l][a];
 int j=select(q);
 if(l==3)action=r?k[j]:j;
 int key=j;
 if(r){int mask=k[j],h=0;for(int a=1;a<=6;a++)h=h*6+((mask>>a&1)?(mask&128?!!D[i].c[a]:D[i].c[a]):0);key=h;}
 ids[l]=key;
 if(l>1)changed[l][!!r]+=key!=ids[l-1];
 }
 for(int l=1;l<=20;l++)different[l][!!r]+=ids[l]!=ids[20];
 return action;
}
int main(){
 init();
 for(int l=1;l<=20;l++){
 ifstream in("B/4-"+to_string(l*5)+".w");assert(in);int f;float v;string line;int n=2;
 while(in>>f>>v){if(w[f])assert(w[f]==v);else w[f]=v,level[f]=l;getline(in,line);n++;}assert(n==5*l);
 }
 mt19937 rng(222781);int N=20000;
 for(int g=0;g<N;g++){
 int m=32767,b=0;
 while(m){
 int i=roll(rng);for(int r=2;r;r--){int k=act(i,m,b,r);draw(i,k,roll(rng));}
 int j=act(i,m,b,0);if(j<6)b+=D[i].p[j];m^=1<<j;
 }}
 cout<<"K,hold_change_pct,row_change_pct,hold_diff_100_pct,row_diff_100_pct\n";
 for(int l=1;l<=20;l++)cout<<5*l<<","<<changed[l][1]/6000.<<","<<changed[l][0]/3000.<<","<<different[l][1]/6000.<<","<<different[l][0]/3000.<<endl;
}
