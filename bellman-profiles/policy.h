#define HUMAN
#include "model.h"
W weights={};
struct Act{int a,k,q,type,x,c,v,open;};
struct State{
 int i,m,b,r,n,u,L,S;Dice &d;
 Act A[16];int len=0,B=0;
 int o(int l){return m>>l&1;}
 State(int i,int m,int b,int r):i(i),m(m),b(b),r(r),n(pc(m)),u(pc(m&63)),d(D[i]){
 S=usum[m&63];L=b+3*S-63;
 F q60=baseline(i,m,r);features(i,m,b,r,[&](int f,int a,int v){q60[a]+=weights[f+(r?H:0)]*v;});
 if(!r){
 for(int l=0;l<15;l++)if(o(l)){
 int v=d.p[l],x=l+1,z=v-3*x,q=v;
 if(l<6){q+=5;if(b<63&&b+5*S>=63){if(z<0&&L+z<0)q-=20;if(u<=3)q+=z;}}
 else q+=(l==7?-4:l==10?7:l==11&&!v?6:l==13?-13:l==14?6:0);
 A[len++]={l,l,int(q60[l]),l<6?1:l+1,l<6?x:0,l<6?d.c[x]:0,v,l<6};
 }
 }else{
 int k[16],N=options(i,m,k);
 for(int j=0;j<N;j++){
 int mask=k[j],v=0,c=0,id=0,distinct=0,x=0;
 for(int h=1;h<=6;h++)if((mask>>h&1)&&d.c[h]){
 int z=mask&128?1:d.c[h];v+=z*h;c+=z;distinct++;x=h;id|=1<<h;if(z>1)id|=1<<(h+6);
 }
 int t=0,q=0;
 if(j>0&&j<=pc(d.mask)){t=1;q=4*c+x+7*o(x-1)+3*(c>=2&&x>=5&&!o(x-1)&&o(8))-22*(n==u&&!o(x-1));}
 else if(mask&128){t=(mask&2)?2:3;
 if(j==1+pc(d.mask)&&o(11))t=3;else t=2;
 q=t==3?17*(c>=4):20*(c==5);}
 else if(j==N-1){t=7;q=d.p[11]*o(11)+d.p[12]*o(12);}
 else if(j==N-2){t=6;q=15*o(7);}
 else if(j==N-3)t=5;
 else if(j){t=4;q=d.p[7]*o(12);}
 q=q60[j];Act a={j,mask,q,t,distinct==1?x:0,c,v,distinct==1?o(x-1):0};
 int l=0;while(l<len&&A[l].v!=v)l++; // resolve collisions by actual held dice
 for(l=0;l<len;l++)if(A[l].v==v&&A[l].c==c){
 int ma=A[l].k,old=0;
 for(int h=1;h<=6;h++)if((ma>>h&1)&&d.c[h]){old|=1<<h;if(!(ma&128)&&d.c[h]>1)old|=1<<(h+6);}
 if(old==id)break;
 }
 if(l==len)A[len++]=a;else if(q>A[l].q)A[l]=a;
 }}
 
 for(int j=0;j<min(3,len);j++){
 int a=j;for(int l=j+1;l<len;l++)if(A[l].q>A[a].q||(A[l].q==A[a].q&&A[l].a<A[a].a))a=l;
 swap(A[j],A[a]);}
 len=min(3,len);
 if(len==1)return;
 auto duel=[&](int a,int h,bool first){if(a>=0&&h>=0&&(a==0||h==0))B=first?a:h;};
 if(r){
 int all=-1,tri=-1,hi=-1,pairs=-1,st=-1;
 for(int j=0;j<len;j++){auto a=A[j];if(a.c==5)all=j;if(a.x==d.t&&a.c==3)tri=j;
 if(a.x==d.hi&&a.c==2)hi=j;if(a.c==4&&a.v==d.p[7]&&a.x==0&&d.lo)pairs=j;
 if((a.type==2||a.type==3)&&a.c==4&&st<0)st=j;}
 if(d.p[12]&&o(12))duel(all,tri,d.lo+d.hi>=(o(d.t-1)?(r==2?12:10):n/2+(r==2?5:2)));
 else if(d.lo&&!d.t){int U=o(d.hi-1);duel(pairs,hi,(o(7)||o(12))&&d.hi+d.lo>=7+r+2*U+(U&&!(o(7)&&o(12))));}
 else if(d.hi&&!d.t&&st>=0)duel(st,hi,!o(d.hi-1)&&(!o(8)||d.hi<5+(A[st].type==3)));
 }else{
 int chance=-1,scratch=-1,upper=-1,four=-1,dead=-1,live=-1;
 for(int j=len-1;j>=0;j--){auto a=A[j];if(a.k==13)chance=j;if(a.k>=6&&!a.v)scratch=j;
 if(a.k==9)four=j;if(a.k==d.t-1)upper=j;
 if(a.k<6&&b+a.v+5*(S-a.x)<63)dead=j;else live=j;}
 if(d.p[9]&&!d.p[14])duel(upper,four,d.t<=4||L+d.t<14);
 duel(chance,scratch,d.p[13]>=20);
 if(b+5*S>=63&&dead>=0&&live>=0&&B==dead&&!(n<=3&&A[dead].v-A[live].v>=15))B=live;
 }
 }
};
struct ReadW{ReadW(){ifstream in("weights");int f;string line;while(in>>f){in>>weights[f];getline(in,line);}assert(weights[265]);}} loadw;
using X=array<signed char,54>;
X features(State &s,int j){
 X z={};int p=0;auto f=[&](int a){z[p++]=a;};
 auto a=s.A[j],h=s.A[s.B];auto &d=s.d;
 f(s.r);f(s.n);f(s.u);f(s.L);f(s.b);f(s.S);
 for(int i=6;i<15;i++)f(s.o(i));
 auto add=[&](Act a){f(a.type);f(a.x);f(a.c);f(a.v);f(a.open);f(a.q);
 int diff=a.x?a.v-3*a.x:0;
 f(diff);f(s.L+diff);f(a.x&&a.open&&s.b+a.v+5*(s.S-a.x)<63);
 f(a.x&&a.open&&s.b+a.v>=63);
 };
 add(a);add(h);f(a.q-h.q);f(a.v-h.v);f(a.c-h.c);f(a.x-h.x);f(j);f(s.B);f(j==s.B);
 f(d.hi);f(d.lo);f(d.t);f(d.p[13]);f(pc(d.mask));f(s.A[0].q);f(s.len>1?s.A[0].q-s.A[1].q:0);f(s.len);
 f(s.n-s.u);f(s.b+5*s.S-63);f(d.p[9]);f(d.p[12]>0);
 assert(p==54);return z;
}
