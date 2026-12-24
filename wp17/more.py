s=open('window.cpp').read().replace('#include "init.h"','#include "init.h"\niota(order,order+15,0);').replace('for(int n=15;n>=1;n--){','''for(int variant=0;variant<4;variant++){
 iota(order,order+15,0);
 if(variant==1)rotate(order,order+14,order+15);
 if(variant==2)reverse(order,order+15);
 if(variant==3){V[0][63]=0;stats[0][63]={};}
 for(int n=variant==0||variant==3?15:14;n>=1;n--){''').replace('int tail=(1<<15)-(1<<(15-max(0,k-n)));','int tail=0;for(int i=0;i<k-n;i++)tail|=1<<order[14-i];').replace('cout<<n<<","','cout<<variant<<","<<n<<","')
s=s[:-2]+'''
 if(variant==0&&n==15){
 for(int i=0;i<15;i++){
 solve(32767,0,32767^(1<<i));
 cerr<<setprecision(11)<<i<<" "<<ev-V[32767][0]<<endl;
 }
 }
}
}
'''
open('more.cpp','w').write(s)
