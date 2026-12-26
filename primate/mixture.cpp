#include "game.hpp"
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
// Cache order from priority.cpp: B' (lower), B (points), C, A.
struct Policy{unsigned char act[3][252];};
int idx[M][64],states;
Policy *cache;
Policy &policy(int k,int b,int u){return cache[k*states+idx[b][u]];}
void initCache(){
    setup();
    for(int b=1;b<M;b++)for(auto x=ok[b];x;x&=x-1)idx[b][__builtin_ctzll(x)]=states++;
    const char *name="policy.bin";
#ifdef V7
    if(getenv("YATZY_CACHE"))name=getenv("YATZY_CACHE");
#endif
    int fd=open(name,O_RDONLY);
    size_t bytes=4ull*states*sizeof(Policy);
    if(fd<0||lseek(fd,0,SEEK_END)!=(off_t)bytes)throw runtime_error("Regenerate policy.bin");
    cache=(Policy*)mmap(nullptr,bytes,PROT_READ,MAP_PRIVATE,fd,0);
    if(cache==MAP_FAILED)throw runtime_error("mmap");
    close(fd);
}
using Quad=double __attribute__((vector_size(32)));
using Batch=double __attribute__((vector_size(64)));
template<class T> void spread(T *w){
    for(int t=0;t<210;t++){
        int k=ord[t];
        T q=w[k]*(1./6);
        for(int child:down[k])w[child]+=q;
    }
}
double firstRoll[462]={1};
struct Cubic {double coef[10];};
using Card=array<int,15>;
struct Kernel {
    // The first policy index is the SIMD lane. The second selects a block.
    Quad p[4][252];
    void build(int b,int u){
        Quad roll[462]={},stop[252]={};
        for(int a=0;a<4;a++){
            auto &act=policy(a,b,u).act[2];
            for(int i=0;i<252;i++){
                int k=act[i];
                (k==210?stop[i]:roll[k])[a]+=firstRoll[i+210];
            }
        }
        spread(roll);
        for(int r=0;r<4;r++){
            Quad w[462]={};
            auto &act=policy(r,b,u).act[1];
            for(int i=0;i<252;i++){
                int k=act[i];
                w[k==210?210+i:k]+=roll[210+i];
            }
            spread(w);
            for(int i=0;i<252;i++)p[r][i]=w[i+210]+stop[i];
        }
    }
    void project(int b,int u,const Card &card,Cubic *out){
        Quad v[15][4][4]={};
        for(int z=0;z<4;z++){
            auto &act=policy(z,b,u).act[0];
            for(int i=0;i<252;i++){
                int j=act[i];
                if(s[j][i]==card[j])
                    for(int r=0;r<4;r++)v[j][z][r]+=p[r][i];
            }
        }
        for(int x=b;x;x&=x-1){
            int j=__builtin_ctz(x);
            for(int alt=0;alt<2;alt++){
                int id[3]={3,1-alt,2};
                Cubic &q=*out++;
                for(int a=0;a<3;a++)for(int r=0;r<3;r++)for(int z=0;z<3;z++){
                    int i=(a==1)+(r==1)+(z==1),k=(a==2)+(r==2)+(z==2);
                    q.coef[i*(9-i)/2+k]+=v[j][id[z]][id[r]][id[a]];
                }
            }
        }
    }
};
constexpr int edges=M/2*15;
int offset[M];
vector<Cubic> coeff;
vector<Card> cards;
void buildKernels(){
    int n=0;
    for(int b=1;b<M;b++){offset[b]=n;n+=__builtin_popcount(b);}
    coeff.resize(2ull*cards.size()*edges);
    spread(firstRoll);
#pragma omp parallel for schedule(dynamic,32)
    for(int b=1;b<M;b++){
        map<int,Kernel> saved;
        for(int m=0;m<(int)cards.size();m++){
            int u=0;
            for(int j=0;j<6;j++)if(!(b>>j&1))u+=cards[m][j];
            u=min(63,u);
            if(!saved.count(u))saved[u].build(b,u);
            saved[u].project(b,u,cards[m],&coeff[2*(m*edges+offset[b])]);
        }
    }
}
void evaluate(int alt,Batch wb,Batch wc){
    Batch w[10],wa=1.-wb-wc;
    int pos=0;
    for(int i=0;i<=3;i++)for(int k=0;k<=3-i;k++){
        Batch v={} ; v+=1.;
        for(int j=0;j<3;j++)v*=j<i?wb:j<i+k?wc:wa;
        w[pos++]=v;
    }
    vector<Batch> results(cards.size());
#pragma omp parallel for schedule(dynamic,1)
    for(int m=0;m<(int)cards.size();m++){
        Batch L[M];
        L[0]=Batch{}+1.;
        const Cubic *q=&coeff[2*m*edges+alt];
        for(int b=1;b<M;b++){
            Batch sum={};
            for(int x=b;x;x&=x-1,q+=2){
                Batch p={};
                for(int j=0;j<10;j++)p+=w[j]*q->coef[j];
                sum+=p*L[b ^ (x&-x)];
            }
            L[b]=sum;
        }
        results[m]=L[M-1];
    }
    for(int j=0;j<8;j++){
        cout<<alt<<" "<<wb[j]<<" "<<wc[j];
        for(auto v:results)cout<<" "<<v[j];
        cout<<'\n';
    }
    cout.flush();
}
#ifndef SURFACE
int main(int argc,char **argv){
    if(argc!=2)return 1;
    initCache();
    ifstream in(argv[1]);
    while(in>>ws&&!in.eof()){
        Card c;
        for(int j=0;j<15;j++)if(!(in>>c[j])||find(s[j],s[j]+252,c[j])==s[j]+252)
            throw runtime_error("Invalid score");
        cards.push_back(c);
    }
    if(cards.empty())return 2;
    buildKernels();
    cerr<<"Kernels ready"<<endl;
    cout<<setprecision(16);
    int alt;
    while(cin>>alt){
        Batch b,c;
        for(int j=0;j<8;j++)if(!(cin>>b[j]>>c[j])||b[j]<0||c[j]<0||b[j]+c[j]>1+1e-12||alt<0||alt>1)
            throw runtime_error("Supply 8 valid weight pairs after the variant");
        evaluate(alt,b,c);
    }
}
#endif
