#include "Vpair.h"
#include <cassert>
#include <iostream>
using namespace std;
int main(int argc,char**argv){
 Vpair v; auto tick=[&](){v.clk=0;v.eval();v.clk=1;v.eval();};
 v.rst=1;tick();v.rst=0;
 int a[]={32767,16384,3,259,32767,96},r[]={2,0,0,1,0,0},b[]={0,31,20,60,63,38},d[]={65331,66666,12345,66552,11111,55221};
 for(int t=0;t<6;t++){
 v.m=a[t];v.upper=b[t];v.rolls=r[t];int h=0;
 for(int k=0;k<5;k++)h=h*8+d[t]%10,d[t]/=10;
 v.dice=h;v.start=1;tick();v.start=0;
 int i=0,x=0,y=0;
 int n=__builtin_popcount(v.m),actions=n+(r[t]?31:0),skip=(15-n)*2;
 while(!(x&&y)&&i<16000000){tick();i++;if(v.da)x=i;if(v.db)y=i;}
 cout<<t<<" "<<x<<" "<<y<<" "<<int(v.ca)<<" "<<int(v.cb)<<" "<<v.va<<" "<<v.vb<<endl;
 if(x!=actions*220055+skip||y!=actions*atoi(argv[1])+skip||v.ca!=v.cb||v.va!=v.vb)return 1;
 }
 cout<<"PASS"<<endl;}
