#include "policy.h"
int main(){prepare();for(int i=0;i<36;i++){int v=0;for(int k=0;k<5;k++)v|=(1+lookup[i][k])<<(3*k);cout<<i<<":draws="<<v<<";\n";}}
