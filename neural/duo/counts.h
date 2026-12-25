#include "model.h"
struct Duo{
 Model keep,write;int b[45]={};
 void load(string file){ifstream f(file);string x,y;f>>x>>y;assert(f);keep.load(x);write.load(y);for(auto &v:b)if(!(f>>v))break;}
 int value(Bits u){return u>>44&1?write.value(u)+b[(u>>40&15)<6?(u>>40&15)*6+(u>>45):(u>>40&15)+30]:keep.value(u);}
};
