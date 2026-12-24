#include "gp.h"
#include "batch.h"
int main(int argc,char**argv){
 beginGame();readGP(argv[1]);mt19937 rng(1211);
 vector<int> flips(31),dif(31),changes(31);int n=5000;
 for(int j=0;j<n;j++){
 int m=rng()%32767+1,r=rng()%64;
 int j0=rng()%252+210,k=rng()%3,ix[48];float y[48];int na=actions(m,j0,k,ix,y);
 int v[31][465],winner[31];
 for(steps=1;steps<=30;steps++){
 batch(m,r,v[steps]);int b=0;
 for(int i=1;i<na;i++)if(v[steps][ix[i]]+y[i]*1024>v[steps][ix[b]]+y[b]*1024)b=i;
 winner[steps]=b;if(steps>1)changes[steps]+=b!=winner[steps-1];
 if(steps>2)for(int i=0;i<na;i++)dif[steps]+=v[steps][ix[i]]!=v[steps-2][ix[i]];
 }
 for(int t=1;t<=30;t++)flips[t]+=winner[t]!=winner[4];
 }
 for(int t=1;t<=30;t++)cout<<t<<" "<<changes[t]<<" "<<flips[t]<<" "<<dif[t]<<endl;
}
