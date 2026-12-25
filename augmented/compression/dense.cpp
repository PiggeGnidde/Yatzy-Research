// Independent full-card dynamic program on a rectangular subgame.
// The largest number in one state is 374*6^(15*(open+1)).
#define EXACT_AS_LIBRARY
#include "exact.cpp"
#undef EXACT_AS_LIBRARY
using Word=unsigned long;
constexpr int MAXK=12;
template<int N> struct Num{
    Word v[N];
    void load(const Z& x){
        for(int i=0;i<N;i++)v[i]=mpz_getlimbn(x.get_mpz_t(),i);
    }
    void add(const Num& y){
        unsigned __int128 z=0;
        for(int i=0;i<N;i++){
            z=(z>>64)+v[i]+(unsigned __int128)y.v[i];
            v[i]=z;
        }
    }
    void times(Word y){
        unsigned __int128 z=0;
        for(int i=0;i<N;i++){
            z=(z>>64)+(unsigned __int128)v[i]*y;
            v[i]=z;
        }
    }
    void accept(const Num& y){
        for(int i=N-1;i>=0;i--)if(v[i]!=y.v[i]){
            if(v[i]<y.v[i])*this=y;
            return;
        }
    }
};
using Full=Num<9>;
vector<Full> tab;
vector<array<Full,64>> baseTable;
int stride[15],sizeJ[15],startCard[15],remap[15][51];
vector<int> active;
extern vector<int> representatives[15];
template<int N> Num<N> narrow(const Full& x){
    Num<N> r;memcpy(&r,&x,sizeof r);return r;
}
template<int N>void solveOne(int id,int k){
    using A=Num<N>;
    int u=0,b=0,a[15];
    for(int j=0;j<15;j++){
        int opt=(id/stride[j])%sizeJ[j];
        a[j]=sizeJ[j]==1?startCard[j]:(opt?representatives[j][opt-1]:-1);
        if(a[j]<0)b|=1<<j;
        else if(j<6)u+=a[j];
    }
    u=min(63,u);
    A w[462],unit[51];
    for(int i=0;i<=50;i++)unit[i].load(scale[k]*i);
    auto baseline=narrow<N>(baseTable[b][u]);
    fill(w+210,w+462,baseline);
    for(int j=0;j<15;j++){
        A p[51];
        if(a[j]<0){
            for(int q:scores[j]){
                p[q]=narrow<N>(tab[id+stride[j]*remap[j][q]]);
                p[q].add(unit[q]);
            }
        }else{
            if(a[j]==scores[j].back())continue;
            for(int q:scores[j]){
                int diff=max(0,q-a[j]);
                p[q]=narrow<N>(baseTable[b][min(63,u+(j<6?diff:0))]);
                p[q].add(unit[diff]);
            }
        }
        for(int i=0;i<252;i++)w[i+210].accept(p[s[j][i]]);
    }
    for(int t=0;t<3;t++){
        for(int l=209;l>=0;l--){
            int z=ord[l],*r=down[z];
            w[z]=w[r[0]];
            for(int i=1;i<6;i++)w[z].add(w[r[i]]);
        }
        if(t==2)break;
        for(int l=1;l<462;l++){
            int z=ord[l];
            w[z].times(z>=210?7776:multipliers[z]);
            for(int i=0;i<nn[z];i++)w[z].accept(w[up[z][i]]);
        }
    }
    memcpy(&tab[id],w,sizeof(A));
}
vector<int> representatives[15];
int main(){
    setup();
    for(int i=0;i<210;i++)multipliers[i]=int(pow(6,accumulate(h[i].begin(),h[i].end(),0)));
    scale[0]=1;
    for(int k=1;k<=16;k++)scale[k]=scale[k-1]*470184984576UL;
    int mask=0,n=1,total=0;
    int fixedUpper=0;
    for(int j=0;j<15;j++){
        if(!(cin>>startCard[j]))return 1;
        if(j<6)fixedUpper+=max(0,startCard[j]);
    }
    // A lower improvement (or any improvement with bonus secured) is dominated if
    // an already closed row can do as well on the same hand.
    int guaranteed[252]={};
    for(int j=0;j<15;j++)if(startCard[j]>=0)
        for(int i=0;i<252;i++)
            guaranteed[i]=max(guaranteed[i],s[j][i]-startCard[j]);
    for(int j=0;j<15;j++){
        set<int> q(s[j],s[j]+252);
        scores[j]=vector<int>(q.begin(),q.end());
        int &x=startCard[j];

        stride[j]=n;sizeJ[j]=1;
        if(x==-1){
            mask|=1<<j;active.push_back(j);
            int threshold=0;
            for(int i=0;i<252;i++)threshold=max(threshold,s[j][i]-((j>=6||fixedUpper>=63)?guaranteed[i]:0));
            for(int v:q){
                if(representatives[j].empty()||representatives[j].back()<threshold){
                    representatives[j].push_back(v);
                    sizeJ[j]++;
                }
                remap[j][v]=sizeJ[j]-1;
            }
            if((long long)n*sizeJ[j]>30000000LL)return 2;
            n*=sizeJ[j];
        }else if(q.count(x))total+=x;
        else return 3;
    }
    if(active.size()>MAXK)return 4;
    baseTable.resize(1+mask);tab.resize(n);
    for(int b=mask;;b=(b-1)&mask){
        for(int u=fixedUpper>=63?63:0;u<64;u++)baseTable[b][u].load(plain(b,u));
        if(!b)break;
    }
    vector<int> levels[MAXK+1];
    for(int i=0;i<n;i++){
        int k=0;
        for(int j:active)k+=((i/stride[j])%sizeJ[j]==0);
        levels[k].push_back(i);
    }
    auto t=omp_get_wtime();
    for(int k=0;k<=(int)active.size();k++){
        int len=(mpz_sizeinbase(scale[k+1].get_mpz_t(),2)+9+63)/64;
#pragma omp parallel for schedule(dynamic,128)
        for(int m=0;m<(int)levels[k].size();m++){
            int i=levels[k][m];
            switch(len){
#define SOLVE(N) case N:solveOne<N>(i,k);break;
                SOLVE(1) SOLVE(2) SOLVE(3) SOLVE(4) SOLVE(5) SOLVE(6) SOLVE(7) SOLVE(8) SOLVE(9)
                default:abort();
            }
        }
        cerr<<k<<" "<<levels[k].size()<<" "<<omp_get_wtime()-t<<endl;
    }
    Z num;
    mpz_import(num.get_mpz_t(),9,-1,sizeof(Word),0,0,tab[0].v);
    Z den=scale[active.size()+1];num+=total*den;
    mpq_class ratio(num,den);ratio.canonicalize();
    cout<<active.size()<<" "<<n<<" "<<setprecision(16)<<ratio.get_d()<<" "<<ratio<<endl;
}
