#include "both.h"
int bins=0;
int bucket(int m,int r,int f,int c){
 int rem=w[m&63]-(f+1),d=r-(f+1)*c;
 if(bins==1)return 0;
 if(bins==2)return r>0&&r<=5*w[m&63];
 if(d<=0)return 0;
 if(d>5*rem)return bins-1;
 if(bins==4)return 1+(d>3*rem);
 return 1+int(d>3*rem-5)+int(d>3*rem-2)+int(d>3*rem)+int(d>3*rem+2)+int(d>3*rem+5);
}
struct Player:Duo{
 int correction[36][8]={};
 void load(string file){
 Duo::load("jbase");if(file=="base"){bins=1;return;}
 ifstream f(file);f>>bins;
 for(auto &row:correction)for(int j=0;j<bins;j++)f>>row[j];assert(f);}
 int val(int m,int r,int u){
 int v=value(bits(m,r,u));
 if(u>=420&&u<456)v+=correction[u-420][bucket(m,r,(u-420)/6,u%6)];
 return v;}
};

