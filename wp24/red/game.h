#pragma once
#include<bits/stdc++.h>
// Two players each have their own 15 turns. Initially all 15 slots free.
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
// Alternate turns, player 0 starts. Higher final total wins (1), tie 0.5.
// Bonus is publicly counted as soon as reached. After each turn only
// the new total is public. Dice and selected slot are private.
// Implement int act(int mask,int upper,const int*d,int left,int seat,const int*tot,double u)
// mask = own free slots (initial 32767), upper = own subtotal 0..105 without bonus,
// d[0..4] faces, left=2..0 resamples left, seat=0/1,
// tot[0..29] absolute totals in play order: 0 first,1 first,0 second,1 second,...
// future and current entries -1. u fresh independent private uniform [0,1).
// return slot 0..14 OR 32+positional bit mask of symbols to RESAMPLE (1..31).
// Stateless between calls except deterministic memoization. No access to other data.
