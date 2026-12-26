// A, B, C from priority.cpp and an independent uniform lapse at each decision.
#define SURFACE
#include "mixture.cpp"
namespace lapse {
int ids[]={3,1,2};
vector<int> legal[252];
int term[4][4][4],exps[20][4];
void prepare(){
    initCache();
    spread(firstRoll);
    for(int i=0;i<252;i++){
        for(int k=0;k<210;k++){
            bool ok=true;
            for(int j=0;j<6;j++)if(h[k][j]>d[i][j])ok=false;
            if(ok)legal[i].push_back(k);
        }
        legal[i].push_back(210);
    }
    map<array<int,4>,int> index;
    for(int i=0;i<4;i++)for(int j=0;j<4;j++)for(int k=0;k<4;k++){
        array<int,4> count={};count[i]++;count[j]++;count[k]++;
        int n=index.emplace(count,index.size()).first->second;
        term[i][j][k]=n;
        copy(count.begin(),count.end(),exps[n]);
    }
    assert(index.size()==20);
}
struct Coeff {double c[20];};
struct Transition {
    Quad p[4][252];
    void build(int b,int u){
        Quad roll[462]={},stop[252]={};
        for(int a=0;a<3;a++){
            auto &act=policy(ids[a],b,u).act[2];
            for(int i=0;i<252;i++){
                int k=act[i];
                (k==210?stop[i]:roll[k])[a]+=firstRoll[i+210];
            }
        }
        for(int i=0;i<252;i++){
            double mass=firstRoll[i+210]/legal[i].size();
            for(int k:legal[i])(k==210?stop[i]:roll[k])[3]+=mass;
        }
        spread(roll);
        for(int r=0;r<4;r++){
            Quad w[462]={};
            if(r==3){
                for(int i=0;i<252;i++){
                    Quad mass=roll[210+i]*(1./legal[i].size());
                    for(int k:legal[i])w[k==210?210+i:k]+=mass;
                }
            }else{
                auto &act=policy(ids[r],b,u).act[1];
                for(int i=0;i<252;i++){
                    int k=act[i];
                    w[k==210?210+i:k]+=roll[210+i];
                }
            }
            spread(w);
            for(int i=0;i<252;i++)p[r][i]=w[i+210]+stop[i];
        }
    }
    void project(int b,int u,const Card &card,Coeff *out){
        Quad v[15][4][4]={};
        for(int z=0;z<3;z++){
            auto &act=policy(ids[z],b,u).act[0];
            for(int i=0;i<252;i++){
                int j=act[i];
                if(s[j][i]==card[j])
                    for(int r=0;r<4;r++)v[j][z][r]+=p[r][i];
            }
        }
        double share=1./__builtin_popcount(b);
        for(int x=b;x;x&=x-1){
            int j=__builtin_ctz(x);
            for(int i=0;i<252;i++)if(s[j][i]==card[j])
                for(int r=0;r<4;r++)v[j][3][r]+=p[r][i];
            for(int r=0;r<4;r++)v[j][3][r]*=share;
            for(int a=0;a<4;a++)for(int r=0;r<4;r++)for(int z=0;z<4;z++)
                out->c[term[a][r][z]]+=v[j][z][r][a];
            ++out;
        }
    }
};
using Point=array<double,3>; // alpha, beta, lapse
void run(const vector<Point>& grid){
    vector<Batch> basis(grid.size()/8*20);
    for(size_t j=0;j<grid.size();j++){
        auto [a,b,e]=grid[j];
        double w[]={(1-e)*(1-a),(1-e)*a*(1-b),(1-e)*a*b,e};
        for(int t=0;t<20;t++){
            double f=1;
            for(int k=0;k<4;k++)for(int i=0;i<exps[t][k];i++)f*=w[k];
            basis[j/8*20+t][j%8]=f;
        }
    }
    int n=0;
    for(int b=1;b<M;b++){offset[b]=n;n+=__builtin_popcount(b);}
    constexpr int chunk=32;
    for(int start=0;start<(int)cards.size();start+=chunk){
        int count=min(chunk,(int)cards.size()-start);
        vector<Coeff> all(count*edges);
#pragma omp parallel for schedule(dynamic,32)
        for(int b=1;b<M;b++){
            map<int,Transition> saved;
            for(int m=0;m<count;m++){
                auto &card=cards[start+m];
                int u=0;
                for(int j=0;j<6;j++)if(!(b>>j&1))u+=card[j];
                u=min(63,u);
                auto [it,newState]=saved.try_emplace(u);
                if(newState)it->second.build(b,u);
                it->second.project(b,u,card,&all[m*edges+offset[b]]);
            }
        }
        vector<vector<Batch>> result(count,vector<Batch>(grid.size()/8));
#pragma omp parallel for schedule(dynamic,1)
        for(int m=0;m<count;m++){
            vector<Batch> L(M);
            L[0]=Batch{}+1.;
            for(size_t i=0;i<grid.size()/8;i++){
                auto w=&basis[i*20];
                const Coeff *q=&all[m*edges];
                for(int b=1;b<M;b++){
                    Batch sum={};
                    for(int x=b;x;x&=x-1,q++){
                        Batch p={};
                        for(int t=0;t<20;t++)p+=w[t]*q->c[t];
                        sum+=p*L[b^(x&-x)];
                    }
                    L[b]=sum;
                }
                result[m][i]=L[M-1];
            }
        }
        for(auto &row:result){
            for(auto v:row)for(int j=0;j<8;j++)cout<<v[j]<<' ';
            cout<<'\n';
        }
        cout.flush();cerr<<start+count<<" cards "<<omp_get_wtime()<<endl;
    }
}
}
#ifndef SWITCH8
int main(int argc,char **argv){
    if(argc!=2)return 1;
    lapse::prepare();
    ifstream in(argv[1]);
    while(in>>ws&&!in.eof()){
        Card c;
        for(int j=0;j<15;j++)if(!(in>>c[j])||find(s[j],s[j]+252,c[j])==s[j]+252)
            throw runtime_error("Invalid score");
        cards.push_back(c);
    }
    vector<lapse::Point> grid;
    while(cin>>ws&&!cin.eof()){
        lapse::Point pt;
        for(auto &x:pt)if(!(cin>>x)||x<0||x>1)return 2;
        grid.push_back(pt);
    }
    if(grid.empty()||cards.empty())return 2;
    while(grid.size()%8)grid.push_back(grid[0]);
    cout<<setprecision(16);
    lapse::run(grid);
}
#endif
