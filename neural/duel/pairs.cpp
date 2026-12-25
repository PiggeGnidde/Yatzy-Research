#include "rank.h"
int main(){prepare();readV();precision=11;Policy p;p.load("12-26-12");
 ifstream in("states",ios::binary);
 for(int t=0;t<630000;t++){
 int q[4];in.read((char*)q,16);assert(in);auto [m,r,j,i]=q;
 if(!(m&(m-1)))continue;
 for(int u=m;u;u&=u-1){int l=__builtin_ctz(u),id=ids[j][l];p.v[id]=p.val(m,r,id);}
 PairChoice a(p,m,j);assert(i==a.order[0]);auto f=inputs(a,m,r,j);
 double gain=a.value(a.order[1],m,r,j)-a.value(i,m,r,j);
 fwrite(f.data(),4,55,stdout);fwrite(&gain,8,1,stdout);
 }}
