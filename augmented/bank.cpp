#include<bits/stdc++.h>
#include<omp.h>
using namespace std;
using D=array<int,6>;
vector<D>d,h;
void gen(D a={},int j=0,int n=5) {
    if(j==6) {
        (n?h:d).push_back(a);
        return;
    }
    for(int i=0;i<=n;i++) {
        a[j]=i;
        gen(a,j+1,n-i);
    }
}

int s[15][252];
const int M=32768;
double V[M][64];
uint64_t ok[M];
// Enumerate unordered hands, score them and propagate possible upper sums.
void init() {
    gen();
    for(int i=0;i<252;i++) {
        auto a=d[i];
        int sum=0,p=0,t=0;
        for(int j=1;j<=6;j++) {
            int n=a[j-1];
            sum+=s[j-1][i]=n*j;
            if(n>=2) {
                if(p)s[7][i]=2*(p+j);
                p=j;
            }
            if(n>=3)t=j;
            if(n>=4)s[9][i]=4*j;
            if(n==5)s[14][i]=50;
        }
        s[6][i]=2*p;
        s[8][i]=3*t;
        s[10][i]=a==D{1,1,1,1,1,0}?15:0;
        s[11][i]=a==D{0,1,1,1,1,1}?20:0;
        s[12][i]=t&&s[7][i]?sum:0;
        s[13][i]=sum;
    }
    ok[M-1]=1;
    for(int b=M-1;b;b--)for(int x=b;x;x&=x-1) {
        int j=__builtin_ctz(x),c=b^(1<<j);
        for(int l=0;l<=(j<6?5:0);l++) {
            int q=l*(j+1);
            ok[c]|=ok[b]<<q;
            if(q&&ok[b]>>(64-q))ok[c]|=1ull<<63;
        }
    }
    V[0][63]=50;
}

using F=double;
struct alignas(64) Row {
    F x[64];
};
Row T[M][64];
int down[462][6],up[462][6],nn[462],ord[462],cut[M];
// Directed graph of multisets with edges for adding one die.
void setup() {
    init();
    map<D,int> idx;
    for(int i=0;i<462;i++) {
        D a=i<210?h[i]:d[i-210];
        idx[a]=ord[i]=i;
    }
    sort(ord,ord+210,[](int i,int j) {
        return accumulate(h[i].begin(),h[i].end(),0)<accumulate(h[j].begin(),h[j].end(),0);
    }
    );
    for(int k=0;k<210;k++)for(int j=0;j<6;j++) {
        D a=h[k];
        a[j]++;
        int i=idx.at(a);
        down[k][j]=i;
        up[i][nn[i]++]=k;
    }
    for(int b=0;b<M;b++) {
        int m=63;
        for(int j=0;j<6;j++)if(b>>j&1)m-=5*(j+1);
        cut[b]=max(0,m-1);
    }
    for(auto &x:T[0][63].x)x=50;
}

// A replacement through a shared four-die subhand consumes bit B.
template<int B> inline void exchange(Row*w) {
    for(int l=84;l<210;l++) {
        int *r=down[ord[l]];
        auto &src=w[r[__builtin_ctz(B)]];
        for(int j=0;j<6;j++)if((1<<j)!=B) {
            auto &dst=w[r[j]];
            for(int t=0;t<64;t+=B*2)for(int m=t;m<t+B;m++)dst.x[m+B]=max(dst.x[m+B],src.x[m]);
        }
    }
}

// Backwards induction over 64 bank masks in parallel.
void solve(int b,int u) {
    Row w[462]={};
    for(int x=b;x;x&=x-1) {
        int j=__builtin_ctz(x),c=b^(1<<j);
        for(int i=0;i<252;i++) {
            int q=s[j][i];
            auto &v=T[c][clamp(u+(j<6?q:0),cut[c],63)];
            for(int m=0;m<64;m++)w[210+i].x[m]=max(w[210+i].x[m],v.x[m]+q);
        }
    }
    exchange<1>(w);
    exchange<2>(w);
    exchange<4>(w);
    exchange<8>(w);
    exchange<16>(w);
    exchange<32>(w);
    for(int t=0;t<3;t++) {
        for(int l=209;l>=0;l--) {
            int k=ord[l],*r=down[k];
            for(int m=0;m<64;m++)w[k].x[m]=(w[r[0]].x[m]+w[r[1]].x[m]+w[r[2]].x[m]+w[r[3]].x[m]+w[r[4]].x[m]+w[r[5]].x[m])*(1.0/6);
        }
        if(t==2)break;
        for(int l=1;l<462;l++) {
            int k=ord[l];
            for(int j=0;j<nn[k];j++) {
                auto &v=w[up[k][j]];
                for(int m=0;m<64;m++)w[k].x[m]=max(w[k].x[m],v.x[m]);
            }
        }
    }
    T[b][u]=w[0];
}

// Print initial-state values to stdout, progress to stderr.
int main() {
    setup();
    double start=omp_get_wtime();
    for(int k=1;k<=15;k++) {
#pragma omp parallel for schedule(dynamic,2)
        for(int b=1;b<M;b++)if(__builtin_popcount(b)==k)for(auto x=ok[b]|(1ull<<cut[b]);x;x&=x-1) {
            int u=__builtin_ctzll(x);
            if(u>=cut[b]&&(u!=cut[b]||ok[b]&(~0ull>>(63-u))))solve(b,u);
        }
        cerr<<k<<" "<<omp_get_wtime()-start<<endl;
    }
    cout<<setprecision(9);
    for(int m=0;m<64;m++)cout<<m<<" "<<T[M-1][0].x[m]<<endl;
}

