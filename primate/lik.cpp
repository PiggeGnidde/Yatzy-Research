#include "model.hpp"
#ifndef NCARDS
#define NCARDS 17
#endif
F L[NCARDS][M];
int obs[NCARDS][15];
// L[m][b] sums all paths to the observed scores on the remaining rows b.
void likelihood(int m,int b){
    int n=__builtin_popcount(b),u=0;
    for(int j=0;j<6;j++)if(!(b>>j&1))u+=obs[m][j];
    u=min(63,u);
    auto &table=plan(b,u);
    F w[462],p[462],end[252],values[15][51];
    int ids[15],ns=0;
    for(int x=b;x;x&=x-1){
        int j=__builtin_ctz(x),c=b^(1<<j);
        ids[ns++]=j;
        F shift={};
        if(j==13)shift=C*(-(n-1.f)/14);
        for(int q=0;q<=(j<6?(j+1)*5:0);q+=j+1)values[j][q]=disc*table[c][U(c,u+q)]+shift+float(q);
        if(j>=6)for(int q=1;q<=50;q++)values[j][q]=values[j][0]+(j==14?Y:F{}+float(q));
    }
    for(int i=0;i<252;i++){
        F mx=values[ids[0]][s[ids[0]][i]];
        for(int l=1;l<ns;l++){
            int j=ids[l];
            mx=_mm512_max_ps(mx,values[j][s[j][i]]);
        }
        F num={},den={};
        for(int l=0;l<ns;l++){
            int j=ids[l],q=s[j][i];
            F y=expo((values[j][q]-mx)*inv);
            den+=y;
            if(q==obs[m][j])num+=y*L[m][b^(1<<j)];
        }
        end[i]=p[210+i]=num/den;
        w[210+i]=mx;
    }
    for(int r=0;r<3;r++){
        for(int l=209;l>=0;l--){
            int k=ord[l],*a=down[k];
            w[k]=(w[a[0]]+w[a[1]]+w[a[2]]+w[a[3]]+w[a[4]]+w[a[5]])*(1.f/6);
            p[k]=(p[a[0]]+p[a[1]]+p[a[2]]+p[a[3]]+p[a[4]]+p[a[5]])*(1.f/6);
        }
        if(r==2)break;
        for(int i=0;i<252;i++){
            int *hs=holds[i],nhh=nh[i]-1;
            F mx=w[210+i];
            for(int j=0;j<nhh;j++)mx=_mm512_max_ps(mx,w[hs[j]]);
            F den=expo((w[210+i]-mx)*inv),num=den*end[i];
            for(int j=0;j<nhh;j++){
                int k=hs[j];
                F y=expo((w[k]-mx)*inv);
                num+=y*p[k];
                den+=y;
            }
            w[210+i]=mx;
            p[210+i]=num/den;
        }
    }
    L[m][b]=p[0];
#ifdef VISITS
    // Each group of eight lanes repeats one parameter set. Tilt full histories
    // by exp(+/- .01 * number of live turns in a regime). Lane 7 excludes
    // histories that ever went below par with an attainable bonus.
    int faces=0;
    for(int j=0;j<6;j++)if(b>>j&1)faces+=j+1;
    if(u<63 && u+5*faces>=63){
        int par=u+3*faces-63;
        int regime=par<0?0:par<5?1:2;
        for(int base:{0,8}){
            L[m][b][base+1+2*regime]*=expf(.01f);
            L[m][b][base+2+2*regime]*=expf(-.01f);
            if(regime==0)L[m][b][base+7]=0;
        }
    }
#endif
}
int main(int argc,char**argv){
    if(argc!=2)return 1;
    prep();
    double t=omp_get_wtime();
    ifstream input(argv[1]);
    for(int i=0;i<NCARDS;i++){
        for(int j=0;j<15;j++){
            int &q=obs[i][j];
            if(!(input>>q)||find(s[j],s[j]+252,q)==s[j]+252)throw runtime_error("Invalid score or short input");
        }L[i][0]=F{}+1.f;
    }
    string extra;
    if(input>>extra)throw runtime_error("Too many scores");
    for(int block=0;nextBlock();block++){
        cerr<<block<<" dp "<<omp_get_wtime()-t<<endl;
        for(int n=1;n<=15;n++){
#pragma omp parallel for schedule(dynamic,8)
            for(int b=1;b<M;b++)if(__builtin_popcount(b)==n)for(int m=0;m<NCARDS;m++)likelihood(m,b);
        }
        for(int i=0;i<16;i++){
            double val=0;
            for(int m=0;m<NCARDS;m++)val+=log(double(L[m][32767][i]));
            cout<<setprecision(10)<<val;
            for(int m=0;m<NCARDS;m++)cout<<" "<<L[m][32767][i];
            cout<<endl;
        }
        cerr<<"lik "<<omp_get_wtime()-t<<endl;
    }
}
