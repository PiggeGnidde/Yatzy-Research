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

using F=float;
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

#include<immintrin.h>
using W=__m512;
W *R[M][64];
int bits[]={0,0,0,0,0,0,0,0,0,1,2,4,0,0,8};
int par[]={3,6,9,12,15,18,8,14,12,12,15,20,19,19,50};
int du[]={0,2,4,6,9,12,18},dl[]={0,4,8,12,16,19};
int nu=7,nl=6;
vector<int> scores[15];
int I[15][252];
W flag[16];
__m512i perm[16];
int target[15][51],tid[100],told[100],nt=1;
W val(float x) {
    return _mm512_set1_ps(x);
}

W mx(W x,W y) {
    return _mm512_max_ps(x,y);
}

// Average downwards for rolls. Propagate maxima upwards for holds.
W reduce(W*w) {
    for(int t=0;t<3;t++) {
        for(int l=209;l>=0;l--) {
            int k=ord[l],*r=down[k];
            w[k]=((w[r[0]]+w[r[1]])+(w[r[2]]+w[r[3]])+(w[r[4]]+w[r[5]]))*val(1.f/6);
        }
        if(t==2)break;
        for(int l=1;l<462;l++) {
            int k=ord[l];
            W a=w[k];
            for(int j=0;j<nn[k];j++)a=mx(a,w[up[k][j]]);
            w[k]=a;
        }
    }
    return w[0];
}

void prep() {
    setup();
    for(int j=0;j<15;j++) {
        for(int i=0;i<252;i++) {
            int q=s[j][i];
            if(find(scores[j].begin(),scores[j].end(),q)==scores[j].end())scores[j].push_back(q);
            I[j][i]=q;
        }
        if(!bits[j])for(int q:scores[j])if((j<6&&q<=par[j])||(j>=6&&q<par[j]&&(q==0||q==6||q==12||q==15||q==8||q==10||q==9||q==16))) {
            tid[nt]=j;
            told[nt]=q;
            target[j][q]=nt++;
        }
    }
    for(int a=0;a<16;a++)for(int l=0;l<16;l++) {
        flag[a][l]=(l&a)?0:-1000;
        ((int*)&perm[a])[l]=l|a;
    }
    V[0][63]=50;
    for(int k=1;k<=15;k++) {
#pragma omp parallel for schedule(dynamic,8)
        for(int b=1;b<M;b++)if(__builtin_popcount(b)==k)for(int u=0;u<64;u++) {
            W w[462]={};
            for(int z=b;z;z&=z-1) {
                int j=__builtin_ctz(z);
                for(int i=0;i<252;i++) {
                    int q=s[j][i];
                    w[i+210]=mx(w[i+210],val(q+V[b^(1<<j)][min(63,u+(j<6?q:0))]));
                }
            }
            V[b][u]=reduce(w)[0];
        }
    }
    cerr<<"ref "<<V[M-1][0]<<" nt "<<nt<<endl;
}

// One Bellman update for 16 combinations of four flags at once.
template<bool upper> void solveR(int b,int u,int a) {
    W w[462];
    for(int i=210;i<462;i++)w[i]=val(b?0:V[b][u]);
    int U=du[a%nu],L=dl[(a/nu)%nl];
    for(int j=0;j<15;j++) {
        W p[51];
        int bit=bits[j];
        if(b>>j&1) {
            for(int q:scores[j]) {
                int v=min(63,u+(j<6?q:0)),c=b^(1<<j);
                W*r=R[c][v];
                W y;
                if(upper) {
                    int A=a%nu,B=a/nu;
                    if(j<6)while(du[A]<par[j]-q)A++;
                    else if(!bit)while(dl[B]<par[j]-q)B++;
                    y=r[A+nu*B];
                }
                else {
                    y=r[a];
                    if(target[j][q])y=mx(y,r[target[j][q]]);
                }
                if(bit&&q<(upper?par[j]:1))y=_mm512_permutexvar_ps(perm[bit],y);
                p[q]=y+val(q);
            }
        }
        else {
            if(!upper&&!bit&&(!a||tid[a]!=j))continue;
            int old=bit?(upper?par[j]:50):(upper?max(0,par[j]-(j<6?U:L)):told[a]);
            if(upper&&j<6)old=(old+j)/(j+1)*(j+1);
            for(int q:scores[j]) {
                int delta=max(0,q-old);
                p[q]=val(V[b][min(63,u+(j<6?delta:0))]+delta);
                if(bit)p[q]=mx(p[q],val(V[b][u]+q)+flag[bit]);
            }
        }
        for(int i=0;i<252;i++)w[i+210]=mx(w[i+210],p[I[j][i]]);
    }
    R[b][u][a]=reduce(w);
}

// Retain only adjacent layers in the number of open categories.
template<bool upper>void run() {
    double t=omp_get_wtime();
    int n=upper?nu*nl:nt;
    for(int k=0;k<=15;k++) {
#pragma omp parallel for schedule(dynamic,1)
        for(int b=0;b<M;b++)if(__builtin_popcount(b)==k)for(auto x=ok[b];x;x&=x-1) {
            int u=__builtin_ctzll(x);
            R[b][u]=new W[n];
            for(int a=0;a<n;a++) {
                if(!upper&&a&&(b>>tid[a]&1))continue;
                solveR<upper>(b,u,a);
            }
        }
        if(k)for(int b=0;b<M;b++)if(__builtin_popcount(b)==k-1)for(auto x=ok[b];x;x&=x-1)delete[] R[b][__builtin_ctzll(x)];
        cerr<<upper<<" "<<k<<" "<<omp_get_wtime()-t<<endl;
    }
    cout<<setprecision(9)<<upper<<" "<<R[M-1][0][0][0]<<endl;
    delete[]R[M-1][0];
}

// Print initial-state values to stdout, progress to stderr.
int main() {
    prep();
    run<false>();
    run<true>();
}

