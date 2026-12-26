#include "bonus.h"
struct Rule{
 int i,j,k,op,step;
 int hit(uint64_t x)const{return op>>(((x>>i&1)<<2)|((x>>j&1)<<1)|(x>>k&1))&1;}
};
uint64_t signals(int m,int r,int u){
 uint64_t x=m|(r<<15);
 if(u<420){
 auto &d=a[u%210];int n=0,top=0;
 for(int f=0;f<6;f++){n+=d[f];top=max(top,d[f]);x|=((1ULL<<d[f])-1)<<(21+4*f);}
 x|=uint64_t(u>=210)<<45;x|=uint64_t(n)<<46;x|=uint64_t(top)<<49;
 }else if(u<456){
 int f=(u-420)/6,c=u%6;
 x|=uint64_t(1)<<(21+4*f);x|=uint64_t(c)<<46;x|=1ULL<<52;
 int z=r-(f+1)*c-3*(w[m&63]-f-1);
 for(int i=0;i<8;i++)x|=uint64_t(z>i-4)<<(53+i);
 }
 x|=uint64_t(r>3*w[m&63])<<61;
 x|=uint64_t(r==0)<<62;
 return x;
}

