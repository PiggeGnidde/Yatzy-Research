#include "game.hpp"
using F=float __attribute__((vector_size(64)));
using Values=F[M][64];
F B,Y,C,disc,noise;
#ifdef PAR_POLICY
Values plans[3];
F weights[3];
inline Values& plan(int b,int u){
    int par=u-63;
    for(int j=0;j<6;j++)if(b>>j&1)par+=3*(j+1);
    return plans[par<0?0:par<5?1:2];
}
#else
Values plans[1];
inline Values& plan(int,int){return plans[0];}
#endif
auto *table=plans[0];
int holds[252][33],nh[252],roll[210][7776],nr[210];
float gum[65536];
void prep(){
    setup();
    for(int i=0;i<65536;i++)gum[i]=-log(-log((i+.5)/65536));
    for(int i=0;i<252;i++){
        int fac[]={
            1,1,2,6,24,120
        };
        for(int k=0;k<210;k++){
            int n=0,f=1;
            for(int j=0;j<6;j++){
                int r=d[i][j]-h[k][j];
                if(r<0){
                    n=-1;
                    break;
                }n+=r;
                f*=fac[r];
            }
            if(n<0)continue;
            for(int r=fac[n]/f;r;r--)roll[k][nr[k]++]=i;
            holds[i][nh[i]++]=k;
        }
        holds[i][nh[i]++]=210;
    }
}
inline int U(int b,int u){
    return clamp(u,cut[b],63);
}
void solve(int b,int u,int n){
    F w[462];
    for(int x=b;x;x&=x-1){
        int j=__builtin_ctz(x),c=b^(1<<j);
        F shift={};
        if(j==13)shift=C*(-(n-1.f)/14);
        for(int i=0;i<252;i++){
            int q=s[j][i];
            F a=disc*table[c][U(c,u+(j<6?q:0))]+shift+(j==14&&q?Y:F{}+float(q));
            if(x==b)w[i+210]=a;
            else w[i+210]=a>w[i+210]?a:w[i+210];
        }
    }
    for(int r=0;r<3;r++){
        for(int l=209;l>=0;l--){
            int k=ord[l],*a=down[k];
            w[k]=(w[a[0]]+w[a[1]]+w[a[2]]+w[a[3]]+w[a[4]]+w[a[5]])*(1.f/6);
        }
        if(r==2)break;
        for(int l=1;l<462;l++){
            int k=ord[l];
            for(int j=0;j<nn[k];j++){
                auto v=w[up[k][j]];
                w[k]=v>w[k]?v:w[k];
            }
        }
    }
    table[b][u]=w[0];
}
#include <immintrin.h>
F inv;
inline F expo(F x){
#ifdef LIBEXP
    F z;
    for(int i=0;i<16;i++)z[i]=expf(x[i]);
    return z;
#else
    F a=x*1.44269504f;
    a=_mm512_max_ps(a,_mm512_set1_ps(-125));
    F b=_mm512_roundscale_ps(a,_MM_FROUND_TO_NEAREST_INT|_MM_FROUND_NO_EXC);
    F v=(a-b)*0.69314718f;
    return _mm512_scalef_ps(1.f+v*(1.f+v*(.5f+v*(1.f/6+v*(1.f/24+v*(1.f/120+v/720))))),b);
#endif
}
// Lanes are independent parameter sets. Solve in increasing open-row count.
bool nextBlock(){
    cin>>ws;
    if(cin.eof())return false;
    for(int i=0;i<16;i++){
        float bb,yy,cc,dd,tt;
#ifdef PAR_POLICY
        if(!(cin>>weights[0][i]>>weights[1][i]))throw runtime_error("Incomplete par grid");
#endif
        if(!(cin>>bb>>yy>>cc>>dd>>tt)||dd<0||dd>=1||tt<=0)
        throw runtime_error("Expected 16 complete B Y C D T rows with 0<=D<1 and T>0");
        B[i]=bb;
#ifdef PAR_POLICY
        weights[2][i]=bb;
#endif
        Y[i]=yy;
        C[i]=cc;
        disc[i]=1-dd;
        noise[i]=tt;
    }inv=1.f/noise;
    // Replan once per turn, holding the current bonus weight fixed in forecasts.
    for(auto &policy:plans){
        table=policy;
#ifdef PAR_POLICY
        B=weights[&policy-plans];
#endif
        table[0][63]=B/disc;
        for(int n=1;n<=15;n++){
#pragma omp parallel for schedule(dynamic,4)
            for(int b=1;b<M;b++)if(__builtin_popcount(b)==n){
                unsigned long long seen=0;
                for(auto x=ok[b];x;x&=x-1){
                    int u=U(b,__builtin_ctzll(x));
                    if(!(seen>>u&1))solve(b,u,n);
                    seen|=1ull<<u;
                }
            }
        }
    }
    table=plan(M-1,0);
    return true;
}
