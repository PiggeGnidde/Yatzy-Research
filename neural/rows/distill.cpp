#include "policy.h"
struct Entry{int m,r,j,i;short net[15],truth[15];unsigned char key[15];};
int main(){
 prepare();readV();precision=11;Policy p;p.load("12-26-12");int n=600000;
 vector<Entry> data(n);ifstream f("states",ios::binary);
 for(auto &o:data)f.read((char*)&o,16);
 #pragma omp parallel for firstprivate(p)
 for(int g=0;g<n;g++){
 auto&o=data[g];int m=o.m,r=o.r,j=o.j;
 for(int u=m;u;u&=u-1){
 int i=__builtin_ctz(u),a=ids[j][i],s=score[i][j],z=i<6?max(0,r-s):r;
 o.net[i]=quant(p.val(m,r,a)+512*s);
 o.truth[i]=lround(256*(s+V[m^(1<<i)][z]+50*(r&&!z)-V[m][r]));
 o.key[i]=i<6?(a-420)*4+bucket(m,r,i,(a-420)%6):144+i-6;}}
 for(int many:{0,1}){
 int bias[153]={};
 for(int sweep=0;sweep<4;sweep++)for(int i=0;i<15;i++){
 long gains[153][130]={};
 for(auto &o:data)if(o.m>>i&1){
 int w=-1,h=-99999;
 for(int u=o.m^(1<<i);u;u&=u-1){int l=__builtin_ctz(u);int v=o.net[l]+bias[many?o.key[l]:l];if(v>h)w=l,h=v;}
 if(w>=0){int k=h-o.net[i]+(i>w);if(k>-64&&k<=64)gains[many?o.key[i]:i][64+k]+=o.truth[i]-o.truth[w];}}
 for(int l=0;l<153;l++)if((many?(l<144?l/24:l-138):l)==i){
 long best=LONG_MIN,v=0;
 for(int a=-64;a<=64;a++){v+=gains[l][a+64];long z=v-a*a*30;if(z>best)bias[l]=a,best=z;}}}
 ofstream out(many?"wide":"small");
 for(int l=0;l<153;l++)out<<bias[many?l:l<144?l/24:l-138]<<" ";out<<endl;}}
