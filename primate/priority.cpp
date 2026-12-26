#include "game.hpp"
#include <gmpxx.h>

// The bonus objective only distinguishes the *number* of lower rows left.
// All dice not rolled are padded with dummy rolls, hence one common
// denominator 6^(15*n) for a state with n turns left.
struct Choices {
    unsigned char rows[252]; // bit 6 represents any lower row
    unsigned char keep[2][462]; // bit 0 = current value, bit j+1 = parent j
};
mpz_class ways[64][10][64];
Choices allowed[64][10][64];
int scaleBy[462];
int threshold;
int subjectiveY=50;
#ifdef V8
double scratch=0;
bool immediate=false;
#endif

void primary(int a,int l,int u){
    Choices &policy=allowed[a][l][u];
    mpz_class w[462];
    bool live=u<63 && u+5*([&]{
        int sum=0;
        for(int j=0;j<6;j++)if(a>>j&1)sum+=j+1;
        return sum;
    }())>=63;
    for(int i=0;i<252;i++){
        int forced=0;
        if(live && threshold)
            for(int j=0;j<6;j++)if((a>>j&1) && d[i][j]>=threshold)forced|=1<<j;
        int options=forced?forced:((live && threshold && l)?64:(a|(l?64:0)));
        int mask=0;
        auto &best=w[i+210];
        for(int x=options;x;x&=x-1){
            int j=__builtin_ctz(x);
            const auto &v=j==6?ways[a][l-1][u]:ways[a^(1<<j)][l][min(63,u+s[j][i])];
            if(!mask || v>best){best=v;mask=1<<j;}
            else if(v==best)mask|=1<<j;
        }
        policy.rows[i]=mask;
    }
    for(int r=0;r<3;r++){
        for(int t=209;t>=0;t--){
            int k=ord[t];
            w[k]=0;
            for(int child:down[k])w[k]+=w[child];
        }
        if(r==2)break;
        for(int k=1;k<462;k++)w[k]*=scaleBy[k];
        for(int t=1;t<462;t++){
            int k=ord[t],mask=1;
            for(int j=0;j<nn[k];j++){
                auto &v=w[up[k][j]];
                if(v>w[k]){w[k]=v;mask=2<<j;}
                else if(v==w[k])mask|=2<<j;
            }
            policy.keep[r][k]=mask;
        }
    }
    ways[a][l][u]=w[0];
}

struct EV {
    double lower,upper,bonus;
    EV &operator+=(const EV &x){
        lower+=x.lower;upper+=x.upper;bonus+=x.bonus;return *this;
    }
};
EV ev[M][64];
enum Goal { LOWER, POINTS, STANDARD };
template<Goal G> inline bool better(EV v,EV best){
    if constexpr(G==LOWER){
        if(abs(v.lower-best.lower)>1e-10)return v.lower>best.lower;
        return v.upper>best.upper;
    }
    return v.upper+v.lower+50*v.bonus>best.upper+best.lower+50*best.bonus;
}

#ifdef SAVE_POLICY
struct Policy {unsigned char act[3][252];};
Policy *record[M][64];
ofstream cache;
#endif

template<Goal G> void secondary(int b,int u){
    EV w[462];
#ifdef SAVE_POLICY
    int choice[462];
    auto &actions=*record[b][u];
#endif
    const auto &policy=allowed[b&63][__builtin_popcount(b>>6)][u];
    for(int i=0;i<252;i++){
        int mask=policy.rows[i];
        int options=G==STANDARD?b:((mask&63)|((mask&64)?(b&~63):0));
        EV best={-1e5,0,0};
        for(int x=options;x;x&=x-1){
            int j=__builtin_ctz(x),q=s[j][i];
            EV v=ev[b^(1<<j)][min(63,u+(j<6?q:0))];
            if(j<6)v.upper+=q;
            else v.lower+=(j==14 && q ? subjectiveY : q);
#ifdef V8
            if(!q)v.lower-=scratch;
#ifdef OPEN8
            if(G==STANDARD && b==M-1){
                for(int face=0;face<6;face++)
                    for(int t=0;t<d[i][face];t++)cerr<<face+1;
                cerr<<","<<j<<","<<q<<","<<setprecision(13)<<v.upper+v.lower+50*v.bonus<<'\n';
            }
#endif
#endif
            if(better<G>(v,best)){
                best=v;
#ifdef SAVE_POLICY
                actions.act[0][i]=j;
#endif
            }
        }
#ifdef V8
        // Short-sighted version changes only the recorded scoring action.
        if(immediate && scratch>0){
            best={-1e5,0,0};
            for(int x=options;x;x&=x-1){
                int j=__builtin_ctz(x),q=s[j][i];
                EV v=ev[b^(1<<j)][min(63,u+(j<6?q:0))];
                if(j<6)v.upper+=q;
                else v.lower+=(j==14 && q ? subjectiveY : q);
                if(better<G>(v,best))best=v;
            }
        }
#endif
        w[i+210]=best;
    }
    for(int r=0;r<3;r++){
        for(int t=209;t>=0;t--){
            int k=ord[t];
            EV sum={};
            for(int child:down[k])sum+=w[child];
            w[k]={sum.lower/6,sum.upper/6,sum.bonus/6};
        }
        if(r==2)break;
#ifdef SAVE_POLICY
        choice[0]=0;
#endif
        for(int t=1;t<462;t++){
            int k=ord[t],mask=G==STANDARD?127:policy.keep[r][k];
#ifdef SAVE_POLICY
            choice[k]=min(k,210);
#endif
            EV best=(mask&1)?w[k]:EV{-1e5,0,0};
            for(int j=0;j<nn[k];j++)if(mask&(2<<j)){
                EV v=w[up[k][j]];
                if(better<G>(v,best)){
                    best=v;
#ifdef SAVE_POLICY
                    choice[k]=choice[up[k][j]];
#endif
                }
            }
            w[k]=best;
#ifdef SAVE_POLICY
            if(k>=210)actions.act[r+1][k-210]=choice[k];
#endif
        }
    }
    ev[b][u]=w[0];
}
template<Goal G> void run(double expected){
    for(int n=1;n<=15;n++){
#pragma omp parallel for schedule(dynamic,8)
        for(int b=1;b<M;b++)if(__builtin_popcount(b)==n)
            for(auto x=ok[b];x;x&=x-1)secondary<G>(b,__builtin_ctzll(x));
    }
#ifdef SAVE_POLICY
    for(int b=1;b<M;b++)for(auto x=ok[b];x;x&=x-1)
        cache.write((char*)record[b][__builtin_ctzll(x)],sizeof(Policy));
    cache.flush();
    if(!cache)throw runtime_error("policy write failed");
#endif
    auto v=ev[M-1][0];
    if(G!=STANDARD && abs(v.bonus-expected)>1e-10)abort();
    if(G==STANDARD && subjectiveY==50 &&
#ifdef V8
       (scratch==0 || immediate) &&
#endif
       abs(v.upper+v.lower+50*v.bonus-248.4399894)>1e-6)abort();
    cout<<threshold<<","<<(G==STANDARD?"standard":G==LOWER?"lower":"points")
        <<","<<v.bonus<<","<<v.upper<<","<<v.lower<<","<<50*v.bonus
        <<","<<v.upper+v.lower+50*v.bonus<<endl;
}
int main(int argc,char **argv){
#ifdef V7
#ifdef V8
    if(argc!=5)return 1;
    scratch=stod(argv[3]);
    immediate=stoi(argv[4])!=0;
    if(!isfinite(scratch)||scratch<0||scratch>1000)return 2;
#else
    if(argc!=3)return 1;
#endif
    subjectiveY=stoi(argv[1]);
    if(subjectiveY<1 || subjectiveY>10000)return 2;
#endif
    setup();
#ifdef OPEN8
    ev[0][63].bonus=1;
    cerr<<"hand,row,points,utility\n";
    run<STANDARD>(0);
    return 0;
#endif
#ifdef SAVE_POLICY
#ifdef V7
    cache.open(argv[2],ios::binary);
    // B_lower is unused in v7. Reserve a sparse slot to preserve v5 offsets.
    long long skip=0;
    for(int b=1;b<M;b++)skip+=__builtin_popcountll(ok[b]);
    cache.seekp(skip*sizeof(Policy));
#else
    cache.open("policy.bin",ios::binary);
#endif
    for(int b=1;b<M;b++)for(auto x=ok[b];x;x&=x-1)
        record[b][__builtin_ctzll(x)]=new Policy;
#endif
    ways[0][0][63]=1;
    ev[0][63].bonus=1;
    for(int k=0;k<462;k++){
        int n=k>=210?5:accumulate(h[k].begin(),h[k].end(),0);
        scaleBy[k]=1;
        while(n--)scaleBy[k]*=6;
    }
    cout<<setprecision(12)<<"threshold,secondary,p_bonus,upper,lower,bonus,total"<<endl;
    mpz_class denom;
    mpz_ui_pow_ui(denom.get_mpz_t(),6,225);
    for(int mode:{0,1,3}){
#ifdef SAVE_POLICY
        if(mode==1)continue;
#endif
        threshold=mode;
        for(int n=1;n<=15;n++){
#pragma omp parallel for schedule(dynamic,1)
            for(int a=0;a<64;a++){
                int l=n-__builtin_popcount(a);
                if(l>=0 && l<=9)for(auto x=ok[a|(M-64)];x;x&=x-1)
                    primary(a,l,__builtin_ctzll(x));
            }
        }
        double p=ways[63][9][0].get_d()/denom.get_d();
        cerr<<"threshold "<<mode<<" optimum "<<setprecision(13)<<p<<endl;
#ifdef V7
        if(mode==3)run<LOWER>(p);
#else
        run<LOWER>(p);
#endif
        if(mode==0)run<POINTS>(p);
    }
    threshold=0;
    run<STANDARD>(0);
    return 0;
}
