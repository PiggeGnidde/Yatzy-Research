#include<bits/stdc++.h>
using namespace std;
struct Dice{
 int c[7]={},p[15]={},hi=0,lo=0,t=0,mask=0;
 void init(){
 for(int i=1;i<=6;i++){
 int n=c[i]; p[i-1]=i*n;p[13]+=i*n;
 if(n)mask|=1<<i;
 if(n>=2)lo=hi,hi=i;
 if(n>=3)t=i;
 if(n>=4)p[9]=4*i;
 if(n==5)p[14]=50;
 }
 p[6]=2*hi;p[7]=lo?2*(lo+hi):0;p[8]=3*t;
 p[10]=mask==62?15:0;p[11]=mask==124?20:0;p[12]=t&&lo?p[13]:0;
 }
} D[7776];
void setup(){
 for(int i=0;i<7776;i++){int v=i;for(int k=0;k<5;k++)D[i].c[v%6+1]++,v/=6;D[i].init();}
}
void draw(int &i,int k,int z){
 int y=i,mul=1;
 for(int j=0;j<5;j++,mul*=6){int x=y%6;y/=6;if(k>>(x+1)&1){if(k&128)k^=1<<(x+1);}else{i+=(z%6-x)*mul;z/=6;}}
}
using F=array<float,16>;
struct Sample{int i,m,b,r;F loss;};
int pc(int i){return __builtin_popcount(i);}
int usum[64];
int options(int i,int m,int *k){
 auto &d=D[i];int n=0;k[n++]=0;
 for(int x=6;x;x--)if(d.c[x])k[n++]=1<<x;
 if(m&2048)k[n++]=128+(124&d.mask);
 if(m&1024)k[n++]=128+(62&d.mask);
 if(d.lo)k[n++]=(1<<d.hi)|(1<<d.lo);
 k[n++]=96;k[n++]=112;k[n++]=126;return n;
}
int roll(mt19937 &rng){
 unsigned v;do{v=rng();}while(v>=4294967296ULL/7776*7776);return v%7776;
}
