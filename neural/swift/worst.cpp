#include "policy.h"
int main(){prepare();precision=11;cap=3;samples=36;Policy p;p.load("b4");p.reset(32767,63);
for(int j=210;j<462;j++){int hi;p.work=0;p.choose(32767,63,j,1,hi);if(p.work==108){cout<<j<<endl;return 0;}}return 1;}
