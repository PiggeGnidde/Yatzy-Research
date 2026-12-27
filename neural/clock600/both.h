#include "model.h"
struct Duo{
 Model keep,write;int b[55]={};
 void load(string file){ifstream f(file);string x,y;f>>x>>y;assert(f);keep.load(x);write.load(y);for(auto &v:b)if(!(f>>v))break;}
 int value(Bits u){int idx=5*(u>>39&1);for(int i=0;i<6;i++)idx+=(u>>(21+3*i))&7;return u>>44&1?write.value(u)+b[10+((u>>40&15)<6?(u>>40&15)*6+(u>>45):(u>>40&15)+30)]:keep.value(u)+b[idx];}
};

