#include "Vmask.h"
#include <fstream>
#include <iostream>
using namespace std;
int main(int argc,char**argv){
 Vmask v;int w[1976];ifstream f(argv[1]);for(int&i:w)if(!(f>>i))return 1;
 auto tick=[&](){v.clk=0;v.eval();v.clk=1;v.eval();};
 v.go=1;tick();v.go=0;int count=0;
 for(int layer=0;layer<=2;layer++)for(int j=0;j<(layer==0?23:layer==1?21:1);j++)for(int i=0;i<(layer==0?64:layer==1?23:21);i++){
 v.layer=layer;v.outid=j;v.unitid=j;v.index=i;v.bitpos=0;
 int s=layer==0?j:layer==1?32+j:53;
 for(int k=0;k<3;k++)s=(s*2&127)^(s>=64?3:0);
 for(int k=0;k<4;k++){if(!v.busy)return 2;tick();}
 int grid[]={0,-2,10,-5,86,50,18,30};
 for(int k=0;k<7;k++){
 v.bitpos=k;v.eval();int t=v.token;
 if(v.busy||grid[t%8]*(t>=8?-1:1)!=w[count])return 3;
 tick();}
 count++;}
 cout<<"PASS "<<count<<" logical weights, all 7 MAC cycles"<<endl;
}
