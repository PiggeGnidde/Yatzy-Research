#include "eval.cpp"
#undef main
int main(int argc,char**argv){
 start(argv[1]);load(argv[1]+string("/prev"),weights,3072);Entry e[46];int n=0;
 while(fread(&e[n],sizeof(Entry),1,stdin)){
 if(!(e[n++].code&4096))continue;
 int m=e[0].m,r=e[0].r;
 if(n>=2&&__builtin_popcount(m)>4){
 int hi=-1000000;int x[46][75]={};
 for(int j=0;j<n;j++){
 auto a=e[j];int u=a.code&511,t=a.code>>9&3;
 auto b=item(a);int z=val(m,r,a.j,u);assert(z==a.v);
 for(int i=0;i<21;i++)x[j][i]=lastlayer[i];
 for(int i=0;i<48;i++){int h=1;while(h<32)h=2*h+b.x[weights[64*i+h]];x[j][21+i]=h-32;z+=2*(signed char)weights[64*i+h];}
 x[j][69]=u<420?0:idrow(u)+1;x[j][70]=z;x[j][71]=round(a.q*1024);x[j][72]=t;x[j][73]=a.v;hi=max(hi,z);
 }
 int size=0;for(int i=0;i<n;i++)size+=x[i][70]>=hi-1300;
 if(size>=2)for(int i=0;i<n;i++)if(x[i][70]>=hi-1300){x[i][74]=size--;fwrite(x[i],sizeof(int),75,stdout);}
 }
 n=0;
 }}
