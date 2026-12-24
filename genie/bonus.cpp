#include "base.h"
#include "gen.h"
#include "init.h"
int b,g,z,c=0;long long t=0;
while(cin>>b>>g>>z){
 Solver sol;int h;
 for(int k=0;k<15;k++){cin>>h;for(int j=0;j<15;j++)sol.a[j][k]=j<6?pts[j][h]:0;}
 int up;
 if(!z&&sol.hung(32767,15,up)>=63)c++,t+=g-b;
}
cout<<c<<" "<<t<<endl;
}
