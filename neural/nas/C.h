#include <omp.h>
#include "teach.h"
#ifndef HSIZE
#define HSIZE 16
#endif
constexpr int H=HSIZE,F=64;
struct Params {float a[F][H],b[H][H],c[H];};
constexpr int N=sizeof(Params)/4;
Params W;
struct Hold{int size,top,face,sec,other,sum,single;};
Hold dice[210];
void beginGame(){setup();
 for(int j=0;j<210;j++){
 auto &d=dice[j];for(int i=1;i<=6;i++){int z=a[j][i-1];if(!z)continue;
 d.size+=z;d.sum+=z*i;d.single+=z==1;
 if(z>=d.top){d.sec=d.top;d.other=d.face;d.top=z;d.face=i;}else if(z>=d.sec)d.sec=z,d.other=i;
 }}}
float lim(float u){return clamp(u,-2.f,2.f);}
struct Ctx{
 float x[F],s[7],mar;int m,r,sq;
 void initC(int mask,int req){
 m=mask;r=req;sq=0;fill(x,x+F,0);
 int n=__builtin_popcount(m);
 for(int i=1;i<=6;i++)if(m>>(i-1)&1)sq+=i*i;
 for(int i=0;i<=6;i++)s[i]=1/sqrtf(max(0,sq-i*i)+.25f);
 mar=3*w[m&63]-r+.5f;
 x[0]=1;x[1]=n*.1f;x[2]=1.f/n;x[3]=sqrtf(sq)/8;
 x[4]=r==0?2:r>5*w[m&63]?-2:lim(mar*s[0]);x[5]=r>0&&r<=5*w[m&63];
 for(int i=6;i<15;i++)x[i]=m>>i&1;
 }
 void input(int ix,float *z){
 memcpy(z,x,15*4);fill(z+15,z+F,0);
 if(ix>=420){
 int f=ix<456?(ix-420)/6+1:0;
 z[15]=1;
 if(f){
 int c=(ix-420)%6;z[16]=1;z[17]=f*.25f;z[18]=lim((mar+(c-3)*f)*s[f]);z[19]=(c-3)*f*.125f;z[20]=s[f];z[21]=c*f>=r;
 z[18]=c*f>=r?2:r>c*f+5*(w[m&63]-f)?-2:z[18];
 z[45]=z[18]-x[4];z[46]=(c-3);z[47]=max(0,c-3)*f*.25f;z[48]=s[f]*f*.25f;
 z[49]=r>0&&c*f>=r;z[50]=r>c*f+5*(w[m&63]-f);
 z[51]=s[f]==2;z[52]=x[5]*(z[18]-x[4]);z[53]=r==0;
 }else z[22+ix-456]=1;
 }else{
 auto &d=dice[ix%210];auto &u=a[ix%210];int f=d.face,g=d.other,k=d.top,l=d.sec,n=d.size;
 z[31]=ix>=210;z[32]=n*.5f;z[33]=(d.sum-4*n)*.25f;z[34]=k;z[35]=l;
 z[36]=k*f*.125f;z[37]=l*g*.125f;
 z[38]=n==d.single&&!u[5]&&x[10];z[39]=n==d.single&&!u[0]&&x[11];
 int hits=0,tot=0;for(int i=1;i<=6;i++)if(m>>(i-1)&1)hits+=u[i-1],tot+=u[i-1]*i;
 z[40]=hits;z[41]=tot*.125f;
 if(f&&(m>>(f-1)&1)){
 z[42]=k;z[43]=k*f*.125f;z[44]=lim((mar+(k-3)*f)*s[f])-x[4];}
 z[16]=k==n;z[17]=(k==n&&k>=2&&x[14])?(1<<(k-2)):0;
 z[18]=x[13]*z[33];z[19]=(x[6]&&k)?(k>=2?1.f:.35f)*(f-4):0;
 z[20]=x[7]&&k<=2?(f+g-7)*.25f*l:0;
 z[21]=(x[12]&&n==k+l&&k<=3)?l*(f+g-6)*.25f:0;
 z[22]=x[8]*max(0,k-1)*(f-3)*.25f;
 z[23]=x[9]*max(0,k-1)*(f-2)*.25f;
 z[24]=k>=2&&l>=2;z[25]=d.single==n;
 z[26]=x[10]&&x[11]&&d.single==n&&!u[0]&&!u[5];
 z[27]=k==1;z[28]=k==2;z[29]=k>=3;
 z[30]=(ix>=210?n:0);
 z[45]=float(d.single); z[46]=x[13]*max(0,d.sum-4*n);
 z[47]=x[14]&&k>=2&&k==n&&ix>=210?1<<(k-2):0;
 z[48]=x[7]&&k<=2&&l==1?f+g-7:0;
 z[49]=(k==2&&x[7])?f-3:0;
 z[50]=x[12]&&n==k+l&&k<=3?(k+l-2):0;
 z[51]=z[38]*(n>=3?n-2:0);z[52]=z[39]*(n>=3?n-2:0);
 z[53]=n==d.single&&!u[5]&&!u[0];
 z[54]=n==k&&f!=0&&((m>>(f-1))&1);
 z[55]=n==k&&f!=0&&!((m>>(f-1))&1);
 z[26]=(k>=2&&n==k+l&&x[12])?(f+g-7)*.25f:0;
 z[27]=k==1&&n==1&&x[6]?max(0,f-4):0;
 z[28]=n==k&&x[14]?max(0,k-1):0;
 z[29]=l&&x[7]?(k==2&&l==2?f+g-7:0):0;
 z[30]=(ix>=210?1:-1)*d.sum*.1f;
 z[63]=0;
 z[56]=n==0;
 for(int i=1;i<=6;i++)if(u[i-1]&&((m>>(i-1))&1)){
 int y=u[i-1];
 float diff=lim((mar+(y-3)*i)*s[i])-x[4];
 z[57]+=i*i*y*y/64.f;z[58]+=diff;z[59]+=y>=2;z[60]+=y*i>=r&&r>0;
 z[61]+=lim((mar+(y-2)*i)*s[i])-x[4];z[62]+=i*i*y/36.f;
 }
 z[63]=n==k&&f&&((m>>(f-1))&1)?lim((mar+(k-2)*f)*s[f])-x[4]:0;
 z[45]=(d.sum-4*n)*.25f*(d.single==n);
 z[25]=n==d.single?x[10]+x[11]:0;
 z[29]=x[7]&&(k==2&&l==2)?f+g-7:0;
 z[46]=x[13]*(d.sum-4*n)*.25f*(ix>=210);
 z[28]=x[14]&&k>=3&&n==k?(k==3?1:3):0;
 z[47]=x[14]&&k>=2&&n==k&&ix>=210?(k==2?1:2):0;
 z[38]*=n==4?3:n==3?1:0;
 z[39]*=n==4?3:n==3?1:0;
 z[51]=n==d.single&&n>=2&&!u[5]&&x[10]&&ix>=210;
 z[52]=n==d.single&&n>=2&&!u[0]&&x[11]&&ix>=210;
 z[55]=n==k&&f!=0&&((m>>(f-1))&1)&&ix>=210;
 z[35]=k==2&&l==2&&x[12];
 z[26]=x[12]&&n==k+l&&k==3?(l+1)*(f-3)*.25f:0;
 z[49]=x[7]&&k==2?f-3:0;
 z[37]=(k==1&&n>=1?f-4:0)*.5f;
 z[16]=(k==n&&n>0)?1:0;
 z[24]=k==2&&l==2&&x[7];
 z[19]=x[6]&&k?(k>=2?1.f:.25f)*max(0,f-3):0;
 z[23]=x[9]*max(0,k-1)*f*.2f;
 z[22]=x[8]*max(0,k-1)*f*.2f;
 z[61]=0;z[58]=0;
 for(int i=1;i<=6;i++)if(u[i-1]&&((m>>(i-1))&1)){
 int y=u[i-1];
 z[61]+=lim((mar+(y-2)*i)*s[i])-x[4];
 z[58]+=lim((mar+(y-1)*i)*s[i])-x[4];
 }
 if(k&&((m>>(f-1))&1)){
 z[44]=lim((mar+(k-2)*f)*s[f])-x[4];
 z[63]=(n==k)?lim((mar+(k-1)*f)*s[f])-x[4]:0;
 }

 z[53]=x[7]&&k+l==n&&l==1?f+g-7:0;

 }}
};
inline float origin(int ix){
 if(ix<420)return 0;
 if(ix<456)return -3*((ix-420)/6+1);
 constexpr float mid[]={6,10,9,12,7.5f,10,12.5f,17.5f,0};
 return -mid[ix-456];
}
struct Cell{
 float x[F],a[H],b[H],ga[H],gb[H];
 float eval(Ctx &c,int ix){
 c.input(ix,x);fill(a,a+H,0);fill(b,b+H,0);
 for(int i=0;i<F;i++)for(int j=0;j<H;j++)a[j]+=x[i]*W.a[i][j];
 for(int i=0;i<H;i++){float u=sqrtf(a[i]*a[i]+.0625f);ga[i]=.53125f+.46875f*a[i]/u;a[i]=.53125f*a[i]+.46875f*u;for(int j=0;j<H;j++)b[j]+=a[i]*W.b[i][j];}
 float v=0;for(int j=0;j<H;j++){float u=sqrtf(b[j]*b[j]+.0625f);gb[j]=.53125f+.46875f*b[j]/u;b[j]=.53125f*b[j]+.46875f*u;v+=b[j]*W.c[j];}
 return v+origin(ix);}
 void grad(float dv,Params &g){
 float db[H],da[H];
 for(int j=0;j<H;j++){g.c[j]+=b[j]*dv;db[j]=dv*W.c[j]*gb[j];}
 for(int i=0;i<H;i++){float u=0;for(int j=0;j<H;j++){g.b[i][j]+=a[i]*db[j];u+=db[j]*W.b[i][j];}da[i]=u*ga[i];}
 for(int i=0;i<F;i++)for(int j=0;j<H;j++)g.a[i][j]+=x[i]*da[j];
 }
};
struct Net{float v[O];void forward(int m,int r){Ctx c;c.initC(m,r);Cell cell;for(int i=0;i<O;i++)v[i]=cell.eval(c,i);}};
