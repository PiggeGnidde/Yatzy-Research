int main(){
 for(int i=0;i<=5;i++)gen({},i,0);
 for(int i=0;i<210;i++)for(int j=0;j<6;j++){auto a=hands[i];a[j]++;child[i][j]=ids[a];}
 for(int i=0;i<252;i++){
 auto a=hands[i+210];int p=0,t=0,sum=0;
 for(int j=0;j<6;j++){
 int n=a[j],x=j+1;pts[j][i]=x*n;sum+=x*n;
 if(n>=2){if(p)pts[7][i]=2*(p+x);p=x;}
 if(n>=3)t=x;
 if(n>=4)pts[9][i]=4*x;
 if(n==5)pts[14][i]=50;
 }
 pts[6][i]=2*p;pts[8][i]=3*t;pts[13][i]=sum;
 if(t&&pts[7][i])pts[12][i]=sum;
 if(!p&&(sum==15||sum==20))pts[sum==15?10:11][i]=sum;
 }
 ok[0][0]=1;
 for(int m=1;m<64;m++){
 int j=__builtin_ctz(m);
 for(int b=0;b<64;b++)if(ok[m&(m-1)][b])for(int k=0;k<=5;k++)ok[m][min(63,b+k*(j+1))]=1;
 }
ifstream("values.bin",ios::binary).read((char*)V,sizeof V);
int target[15]={5,10,15,20,25,30,12,22,18,24,15,20,28,30,50};
cerr<<setprecision(14)<<V[32767][0]<<endl;
