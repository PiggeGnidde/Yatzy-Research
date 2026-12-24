#pragma once
#include<bits/stdc++.h>
// Maximize expected total in 15 turns. Initially all 15 slots free.
// Each turn 5 independent uniform symbols 1..6. Up to twice, resample
// any subset independently. Then consume one free slot j for reward value(j,d).
// Once per game extra 50 if total from slots 0..5 >=63.
inline int value(int j,const int*d){
 int f[7]={},s=0,a=0,b=0,t=0,q=0;
 for(int i=0;i<5;i++)++f[d[i]],s+=d[i];
 for(int i=1;i<=6;i++){
 if(f[i]>=2)b=a,a=i;
 if(f[i]>=3)t=i;
 if(f[i]>=4)q=i;
 }
 if(j<6)return (j+1)*f[j+1];
 int v[]={2*a,b?2*(a+b):0,3*t,4*q,!a&&s==15?15:0,!a&&s==20?20:0,b&&t?s:0,s,f[d[0]]==5?50:0};
 return v[j-6];
}
// implement int act(int freeMask,int upperTotal,const int*d,int resamplesLeft)
// return 0..14 for slot or 32+positional bit mask of symbols to RESAMPLE (1..31)
