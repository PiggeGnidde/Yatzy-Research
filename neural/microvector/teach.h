#define TRAIN
#include "game.cpp"
constexpr int O=465;
struct State{unsigned short m;unsigned char r,pad;};
int ids[462][15]; vector<int> legal[462];
void setup(){
 init();
 for(int j=210;j<462;j++){
 for(int i=0;i<15;i++)ids[j][i]=420+(i<6?i*6+a[j][i]:36+i-6);
 for(int u=0;u<210;u++){bool ok=true;for(int f=0;f<6;f++)ok&=a[u][f]<=a[j][f];if(ok)legal[j].push_back(u);}
 }
}
void readV(){auto fp=fopen("V","rb");if(!fp||fread(V,1,sizeof V,fp)!=sizeof V)abort();fclose(fp);}
void teach(int m,int r,float *t){
 double b[462];for(int j=210;j<462;j++)b[j]=-1e8;
 for(int h=m;h;h&=h-1){
 int i=__builtin_ctz(h),l=m^(1<<i);
 double c[51];for(int z=0;z<=(i<6?5:0);z++){
 int y=z*(i+1),s=max(0,r-y);double bonus=(r&&!s)*50;
 c[y]=V[l][s]+bonus-V[m][r];t[420+(i<6?6*i+z:36+i-6)]=c[y];}
 for(int j=210;j<462;j++){int y=score[i][j];b[j]=max(b[j],c[i<6?y:0]+y);}
 }
 for(int k=0;k<2;k++){
 for(int j=209;j>=0;j--){auto &d=up[j];b[j]=(b[d[0]]+b[d[1]]+b[d[2]]+b[d[3]]+b[d[4]]+b[d[5]])*(1./6);t[210*k+j]=b[j];}
 if(k==0)for(int j=1;j<462;j++)for(int i:dn[j])b[j]=max(b[j],b[i]);
 }
}
int roll(int u,mt19937 &rng){while(u<210)u=up[u][uniform_int_distribution<int>(0,5)(rng)];return u;}
int actions(int m,int j,int k,int *ix,float *y){
 int n=0;if(k)for(int u:legal[j]){ix[n]=210*(k-1)+u;y[n++]=0;}
 for(int h=m;h;h&=h-1){int i=__builtin_ctz(h);ix[n]=ids[j][i];y[n++]=score[i][j];}return n;}
int pick(int m,int j,int k,float *v,float *t,double *loss,mt19937 &rng){
 int ix[48];float y[48];int n=actions(m,j,k,ix,y),best=0;float z=-1e8,w=-1e8;
 for(int i=0;i<n;i++){float q=v[ix[i]]+y[i];if(q>z)best=i,z=q;w=max(w,t[ix[i]]+y[i]);}
 *loss+=double(w)-(t[ix[best]]+y[best]);int u=ix[best];
 return u<420?roll(u%210,rng):-(u<456?(u-420)/6:u-450)-1;
}


