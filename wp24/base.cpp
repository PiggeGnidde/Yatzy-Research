#undef act
#define act singlePlayer
#include "../wp22/red/bot.cpp"
#undef act
int secondbot(int m,int b,const int*d,int r,int,const int*,double){return singlePlayer(m,b,d,r);}
