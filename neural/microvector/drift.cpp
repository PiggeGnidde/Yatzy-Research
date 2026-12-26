#include "model.h"
int main(int argc,char**argv){
 setup();Mono p;p.load(argv[1]);mt19937 gen(91355);int changed=0,late=0;
 for(int i=0;i<20000;i++){
 int m=1+gen()%32767,r=gen()%64,j=210+gen()%252,k=gen()%3,raw=0;
 for(int f=0;f<6;f++)for(int l=0;l<a[j][f];l++)raw=8*raw+f+1;
 auto end=choose(p,m,r,j,k,raw,7000);
 changed+=end.action!=choose(p,m,r,j,k,raw).action;
 late+=end.action!=choose(p,m,r,j,k,raw,7).action;
 }
 cout<<argv[1]<<" changed / 20000 "<<changed<<" after 7 "<<late<<endl;
 for(int i=0;i<=7001;i++)if(settled[i])cout<<i<<" "<<settled[i]<<endl;
}
