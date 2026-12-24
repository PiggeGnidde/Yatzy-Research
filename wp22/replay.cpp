#include "red/game.h"
using namespace std;
int act(int,int,const int*,int);
int main(){
 mt19937 rng(24122026);
 for(int i=0;i<69716*225;i++)uniform_int_distribution<int>(1,6)(rng);
 int b=0,m=32767,total=0;
 for(int t=1;t<=15;t++){
 int x[3][5];for(auto& row:x)for(int &i:row)i=uniform_int_distribution<int>(1,6)(rng);
 int *d=x[0];cout<<t<<" ";
 for(int r=2;r>=0;r--){
 for(int i=0;i<5;i++)cout<<d[i];
 int a=act(m,b,d,r);
 if(a<32){int p=value(a,d);total+=p;if(a<6)b+=p;m^=1<<a;cout<<" slot "<<a<<" +"<<p<<endl;break;}
 cout<<" ("<<a-32<<") ";
 for(int i=0;i<5;i++)if(a>>i&1)d[i]=x[3-r][i];
 }
 }
 cout<<total+(b>=63?50:0)<<endl;
}
