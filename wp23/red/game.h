#pragma once
#include<bits/stdc++.h>
// Two-player tournament, win=1 tie=0.5. Both roles equally often.
// Initially A has 102, B has 100. Order B A B A. Each has two slots to fill,
// each used once. Initially A has slots 0 and 1, B has slots 2 and 3.
// Each turn starts with five new fair independent dice. Up to twice you
// can reroll any subset. Use a remaining slot for points per value(), even
// if zero. No other rewards. After each turn both totals are public.
// All dice and slot choices are private. No cross-game memory.
inline int value(int j,const int*d){
 int f[7]={},p=0,t=0,s=0;
 for(int i=0;i<5;i++)++f[d[i]],s+=d[i];
 for(int i=1;i<=6;i++){if(f[i]>=2)p=i;if(f[i]>=3)t=i;}
 if(j==0)return 2*p;
 if(j==1){for(int i=1;i<=6;i++)if(t&&f[i]==2)return s;return 0;}
 if(j==2)return 3*t;
 return f[d[0]]==5?50:0;
}
// implement int act(int turn,int freeMask,int A,int B,const int*d,int left,double u)
// turn=0..3, freeMask only your available slots (1<<j), A,B current totals,
// d[0..4] faces 1..6, left=2..0 rerolls, u fresh private uniform [0,1).
// return slot index 0..3 OR 32+positional bitmask of dice to REROLL (1..31).
