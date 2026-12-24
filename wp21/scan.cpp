#include "base.h"
struct Vec{double x,y;};
double F[15][141];
Vec turn(Vec *d,double p=1){
 for(int r=0;r<3;r++){
 for(int i=209;i>=0;i--){Vec v={};for(int j:child[i]){v.x+=d[j].x;v.y+=d[j].y;}d[i]={v.x/6,v.y/6};}
 if(r<2)for(int i=0;i<210;i++)for(int j:child[i])if(p*(d[i].x-d[j].x)+(1-p)*(d[i].y-d[j].y)>0)d[j]=d[i];}
 return d[0];
}
Vec br(int a,int b,int c,int diff,double p){
 Vec d[462];
 for(int i=0;i<252;i++){int j=pts[c][i]-diff+70;d[i+210]={1-F[a][j],1-F[b][j]};}
 return turn(d,p);
}
#include "init.h"
for(int a=0;a<15;a++)for(int k=-70;k<=70;k++){
 Vec d[462];for(int i=0;i<252;i++)d[i+210]={.5+.5*((pts[a][i]>k)-(pts[a][i]<k)),0};
 F[a][k+70]=turn(d).x;
}
cout<<setprecision(13);
for(int a=0;a<15;a++)for(int b=a+1;b<15;b++)for(int c=0;c<15;c++)for(int diff=-20;diff<=30;diff++){
 Vec l=br(a,b,c,diff,0),r=br(a,b,c,diff,1);
 double best=min(l.y,r.x);
 if(l.x>=l.y-1e-8||r.x<=r.y+1e-8)continue;
 double p=0,v=0;
 for(int i=0;i<30;i++){
 p=(r.y-l.y)/((l.x-l.y)-(r.x-r.y));v=l.y+p*(l.x-l.y);
 Vec m=br(a,b,c,diff,p);
 if(m.y+p*(m.x-m.y)<v+1e-12)break;
 if(m.x<m.y)l=m;else r=m;
 }
 if(best-v>1e-8)cout<<best-v<<" "<<a<<" "<<b<<" "<<c<<" "<<diff<<" "<<p<<" "<<1-v<<" "<<1-br(a,b,c,diff,1).x<<" "<<1-br(a,b,c,diff,0).y<<'\n';
}
}
