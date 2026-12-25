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
}
