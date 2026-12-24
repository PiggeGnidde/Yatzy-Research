#include "engine.h"
int main(int argc,char**argv){
 init();
 for(int i=1;i<argc;i+=2){
 int g=atoi(argv[i]);double R=atof(argv[i+1]);solve(g,R,3);
 for(int k=g-1;k<=373;k++){
 double x=f[M][max(0,331-k)][min(42,373-k)];
 cout<<setprecision(12)<<R<<" "<<k<<" "<<x<<endl;if(x<=0)break;
 }
 }}
