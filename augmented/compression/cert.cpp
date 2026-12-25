#include "game.hpp"
#include <immintrin.h>
using W = int __attribute__((vector_size(64)));
constexpr int scale=500000;
W val(int x){return _mm512_set1_epi32(x);}
W mx(W x,W y){return _mm512_max_epi32(x,y);}
W mn(W x,W y){return _mm512_min_epi32(x,y);}
template<bool upper> W reduce(W*w){
    for(int t=0;t<3;t++){
        for(int l=209;l>=0;l--){
            int k=ord[l],*r=down[k];
            W z=(w[r[0]]+w[r[1]])+(w[r[2]]+w[r[3]])+(w[r[4]]+w[r[5]]);
            w[k]=(z+(upper?5:0))/6;
        }
        if(t==2)break;
        for(int l=1;l<462;l++){
            int k=ord[l]; W a=w[k];
            for(int j=0;j<nn[k];j++)a=mx(a,w[up[k][j]]);
            w[k]=a;
        }
    }
    return w[0];
}
int base[M][80];
W *R[M][64];
int bits[]={0,0,0,0,0,0,0,0,0,1,2,4,0,0,8};
int par[]={3,6,9,12,15,18,10,16,15,16,15,20,21,21,50};
int du[]={0,1,2,3,4,5,6,8,9,10,12,15,18},dl[]={0,3,6,9,13,17,21};
constexpr int nu=size(du),nl=size(dl);
vector<int> scores[15];
W flag[16],perm[16];
int target[15][51],tid[200],told[200],nt=1;
int bound[15][51];
template<bool upper>void prep(){
    setup();
    for(int j=0;j<15;j++){
        set<int> q(s[j],s[j]+252);
        scores[j]=vector<int>(q.rbegin(),q.rend());
        if(!bits[j])for(int x:q)if(x<*q.rbegin()){
            tid[nt]=j;told[nt]=x;target[j][x]=nt++;
        }
        for(int v=0;v<=*q.rbegin();v++)bound[j][v]=*q.lower_bound(v);
    }
    for(int a=0;a<16;a++)for(int l=0;l<16;l++){
        flag[a][l]=(l&a)?0:-500*scale;perm[a][l]=l|a;
    }
    fill(base[0]+63,base[0]+80,50*scale);
    for(int k=1;k<=15;k++){
#pragma omp parallel for schedule(dynamic,8)
        for(int b=1;b<M;b++)if(__builtin_popcount(b)==k){
            for(int u=0;u<64;u+=16){
                W w[462]={};
                for(int z=b;z;z&=z-1){
                    int j=__builtin_ctz(z);
                    W p[51];
                    for(int q:scores[j])
                        p[q]=val(q*scale)+W(_mm512_loadu_si512(base[b^(1<<j)]+min(63,u+(j<6?q:0))));
                    for(int i=0;i<252;i++)w[i+210]=mx(w[i+210],p[s[j][i]]);
                }
                _mm512_storeu_si512(base[b]+u,reduce<upper>(w));
            }
            fill(base[b]+64,base[b]+80,base[b][63]);
        }
    }
    cerr<<"ref "<<base[M-1][0]<<" nt "<<nt<<endl;
}
template<bool upper>void solveR(int b,int u,int a){
    W w[462];
    for(int i=210;i<462;i++)w[i]=val(b?0:base[b][u]);
    int U=du[a%nu],L=dl[(a/nu)%nl];
    for(int j=0;j<15;j++){
        W p[51];int bit=bits[j];
        if(b>>j&1){
            W cap=val(600*scale);
            for(int q:scores[j]){
                int v=min(63,u+(j<6?q:0)),c=b^(1<<j);W*r=R[c][v];W y;
                if(upper){
                    int A=a%nu,B=a/nu;
                    if(j<6)while(du[A]<par[j]-q)A++;
                    else if(!bit)while(dl[B]<par[j]-q)B++;
                    y=r[A+nu*B];
                }else{
                    y=r[a];if(target[j][q])y=mx(y,r[target[j][q]]);
                }
                if(bit&&q<(upper?par[j]:1))y=_mm512_permutexvar_epi32(perm[bit],y);
                p[q]=y+val(q*scale);
                // Artificially improving a newly scored row can only help.
                if(upper)p[q]=cap=mn(cap,p[q]);
            }
        }else{
            if(!upper&&!bit&&(!a||tid[a]!=j))continue;
            int old=bit?(upper?par[j]:50):(upper?bound[j][max(0,par[j]-(j<6?U:L))]:told[a]);
            for(int q:scores[j]){
                int delta=max(0,q-old);
                p[q]=val(base[b][min(63,u+(j<6?delta:0))]+delta*scale);
                if(bit)p[q]=mx(p[q],val(base[b][u]+q*scale)+flag[bit]);
            }
        }
        for(int i=0;i<252;i++)w[i+210]=mx(w[i+210],p[s[j][i]]);
    }
    R[b][u][a]=reduce<upper>(w);
}
template<bool upper>void run(){
    double t=omp_get_wtime();prep<upper>();int n=upper?nu*nl:nt;
    for(int k=0;k<=15;k++){
#pragma omp parallel for schedule(dynamic,1)
        for(int b=0;b<M;b++)if(__builtin_popcount(b)==k)for(auto x=ok[b];x;x&=x-1){
            int u=__builtin_ctzll(x);
            R[b][u]=new W[n];for(int a=0;a<n;a++){
                if(!upper&&a&&(b>>tid[a]&1))continue;
                solveR<upper>(b,u,a);
            }
        }
        if(k)for(int b=0;b<M;b++)if(__builtin_popcount(b)==k-1)for(auto x=ok[b];x;x&=x-1)delete[] R[b][__builtin_ctzll(x)];
        cerr<<upper<<" "<<k<<" "<<omp_get_wtime()-t<<endl;
    }
    cout<<upper<<" "<<base[M-1][0]<<" "<<R[M-1][0][0][0]<<" "<<scale<<endl;
    delete[]R[M-1][0];
}
int main(int argc,char**argv){
    if(argc==2&&string(argv[1])=="upper")run<true>();
    else if(argc==2&&string(argv[1])=="lower")run<false>();
    else return 1;
}
