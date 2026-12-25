#include "game.hpp"
#include <gmpxx.h>
// One complete turn uses exactly 15 independent base-six digits after
// padding unused rolls. A value with k turns left has denominator 6^(15k).
using Z=mpz_class;
Z scale[17];
int multipliers[210];
vector<int> scores[15];
using Gains=array<unsigned char,252>;
struct Key {
    int b, u; // 64 means no future upper-section bonus
    Gains upper, floor;
    bool operator==(const Key& q)const{
        return b==q.b && u==q.u && upper==q.upper && floor==q.floor;
    }
};
struct Hash{
    size_t operator()(const Key& a) const {
        auto H=hash<string_view>();
        return H({(const char*)a.floor.data(),252})+
          53*H({(const char*)a.upper.data(),252})+1000003u*a.b+a.u;
    }
};
unordered_map<Key,Z,Hash> memo;
unordered_map<int,Z> normal;
long long limitNodes=1500000;
Z integrate(Z *w){
    for(int t=0;t<3;t++){
        for(int l=209;l>=0;l--){
            int k=ord[l],*r=down[k];
            w[k]=w[r[0]]+w[r[1]]+w[r[2]]+w[r[3]]+w[r[4]]+w[r[5]];
        }
        if(t==2)break;
        for(int l=1;l<462;l++){
            int k=ord[l];
            w[k]*=k>=210?7776:multipliers[k]; // align with the best value propagated from a smaller hold
            for(int j=0;j<nn[k];j++){
                const auto& a=w[up[k][j]];
                if(a>w[k])w[k]=a;
            }
        }
    }
    return w[0];
}
int advanceU(int u,int q){
    return u==64?64:min(63,u+q);
}
Z plain(int b,int u){
    if(u==63)return plain(b,64)+scale[__builtin_popcount(b)]*50;
    if(!b)return 0;
    int key=b*65+u;
    if(auto r=normal.find(key);r!=normal.end())return r->second;
    Z w[462];
    const Z& unit=scale[__builtin_popcount(b)-1];
    for(int z=b;z;z&=z-1){
        int j=__builtin_ctz(z);
        Z options[51];
        for(int q:scores[j])
            options[q]=plain(b^(1<<j),advanceU(u,j<6?q:0))+unit*q;
        for(int i=0;i<252;i++)if(options[s[j][i]]>w[210+i])w[210+i]=options[s[j][i]];
    }
    return normal.emplace(key,integrate(w)).first->second;
}
void record(Key& a,int j,int q){
    a.b^=1<<j;
    if(j<6)a.u=advanceU(a.u,q);
    auto& line=(j<6 && a.u!=64)?a.upper:a.floor;
    for(int i=0;i<252;i++)line[i]=max<int>(line[i],s[j][i]-q);
}
int canonical(Key& a){
    int bonus=a.u==63?50:0;
    int maxNew=0;
    for(int j=0;j<6;j++)if(a.b>>j&1)maxNew+=5*(j+1);
    bool collapse=a.u>=63||maxNew==0||
        a.u+maxNew+*max_element(a.upper.begin(),a.upper.end())<63;
    for(int i=0;i<252;i++){
        int x=a.upper[i];
        if(!maxNew&&a.u<63&&a.u+x>=63)x+=50; // guaranteed bonus if recalling this hand
        a.floor[i]=max<int>(a.floor[i],x);
        if(collapse || a.u+x+maxNew<63 || x>50)a.upper[i]=0;
    }
    if(collapse)a.u=64;
    return bonus;
}
Z recall(Key a){
    int k=__builtin_popcount(a.b);
    int bonus=canonical(a);
    Z fixed=scale[k+1]*bonus;
    if(auto r=memo.find(a);r!=memo.end())return fixed+r->second;
    if(memo.size()>=limitNodes)throw runtime_error("node limit");
    Z w[462],low[81],high[31];
    bool usedLow[81]={},usedHigh[31]={};
    for(int i=0;i<252;i++){
        int x=a.floor[i],y=a.upper[i];
        if(!usedLow[x]){
            low[x]=plain(a.b,a.u)+scale[k]*x;
            usedLow[x]=true;
        }
        w[210+i]=low[x];
        if(y){
            if(!usedHigh[y]){
                high[y]=plain(a.b,advanceU(a.u,y))+scale[k]*y;
                usedHigh[y]=true;
            }
            if(high[y]>w[210+i])w[210+i]=high[y];
        }
    }
    for(int z=a.b;z;z&=z-1){
        int j=__builtin_ctz(z);
        Z options[51];
        for(int q:scores[j]){
            auto next=a;
            record(next,j,q);
            options[q]=recall(next)+scale[k]*q;
        }
        for(int i=0;i<252;i++)if(options[s[j][i]]>w[210+i])w[210+i]=options[s[j][i]];
    }
    return fixed+memo.emplace(a,integrate(w)).first->second;
}
#ifndef EXACT_AS_LIBRARY
int main(int argc,char**argv){
    setup();
    for(int i=0;i<210;i++)multipliers[i]=int(pow(6,accumulate(h[i].begin(),h[i].end(),0)));
    scale[0]=1;
    for(int k=1;k<=16;k++)scale[k]=scale[k-1]*470184984576UL;
    if(argc>1)limitNodes=stoll(argv[1]);
    for(int j=0;j<15;j++){
        set<int> q(s[j],s[j]+252);
        scores[j]=vector<int>(q.begin(),q.end());
    }
    int x;
    while(cin>>x){
        Key a{32767,0,{},{}};
        int total=0;
        long long raw=1;
        for(int j=0;j<15;j++){
            if(j&&!(cin>>x))return 2;
            if(x==-1){raw*=scores[j].size()+1;continue;}
            if(!count(scores[j].begin(),scores[j].end(),x))return 3;
            total+=x;record(a,j,x);
        }
        memo.clear();normal.clear();
        try{
            int k=__builtin_popcount(a.b);
            Z num=recall(a)+total*scale[k+1];
            mpq_class ratio(num,scale[k+1]);ratio.canonicalize();
            cout<<k<<" "<<raw<<" "<<memo.size()<<" "<<normal.size()<<" "<<setprecision(16)<<ratio.get_d()<<" "<<ratio<<endl;
        }catch(exception& e){
            cerr<<e.what()<<" "<<memo.size()<<endl;return 4;
        }
    }
    return 0;
}
#endif
