#define SWITCH8
#include "lapse.cpp"
#include "row9.hpp"
constexpr int K=42;
using Wide=double __attribute__((vector_size(64)));
using Narrow=float __attribute__((vector_size(32)));
struct Work {Wide p[K];};
struct alignas(64) Line {Narrow p[K];};
int index9[M],key9[15][51],keys;
int main(int argc,char **argv){
    if(argc!=4&&argc!=5)return 1;
    Wide a={0,0,.15,.15,.30,.30,.45,.45},e={.006,.02,.006,.02,.006,.02,.006,.02};
    if(argc==5) e=Wide{.001,.003,.001,.003,.001,.003,.001,.003};
    Wide w[]={(1-e)*(1-a),(1-e)*a,Wide{},e};
    lapse::prepare();
    load9(argv[2],stoi(argv[3]));
    ifstream in(argv[1]);
    Card card;
    while(in>>ws&&!in.eof()){
        for(int j=0;j<15;j++)if(!(in>>card[j])||find(s[j],s[j]+252,card[j])==s[j]+252)return 3;
        cards.push_back(card);
    }
    int N=cards.size(),k=0;
    double cost[16][K],v;
    while(cin>>v){
        if(k>=K || v<0)return 4;
        cost[15][k]=v;
        for(int n=14;n;n--)if(!(cin>>cost[n][k])||cost[n][k]<0)return 4;
        k++;
    }
    if(!k||!N)return 5;
    for(int j=0;j<15;j++)for(int q:s[j])if(!key9[j][q])key9[j][q]=++keys;
    vector<Line> prev(N);
    for(auto &row:prev)fill_n(row.p,k,Narrow{}+1.f);
    for(int n=1;n<=15;n++){
        vector<int> masks;
        for(int b=1;b<M;b++)if(__builtin_popcount(b)==n){
            index9[b]=masks.size();masks.push_back(b);
        }
        int order[K];iota(order,order+k,0);
        sort(order,order+k,[&](int i,int j){return cost[n][i]<cost[n][j];});
        vector<Line> next(N*masks.size());
#pragma omp parallel for schedule(dynamic,4)
        for(int t=0;t<(int)masks.size();t++){
            int b=masks[t];
            vector<int> groups[64];
            for(int m=0;m<N;m++){
                int u=0;
                for(int j=0;j<6;j++)if(!(b>>j&1))u+=cards[m][j];
                groups[min(63,u)].push_back(m);
            }
            for(int u=0;u<=63;u++)if(!groups[u].empty()){
                lapse::Transition roll;
                roll.build(b,u);
                Wide diff[128][K+1]={};
                for(int i=0;i<252;i++){
                    Wide p={};
                    for(int r:{0,1,3})for(int h:{0,1,3})p+=w[r]*w[h]*roll.p[r][i][h];
                    for(int z=0;z<2;z++){
                        auto opt=options9(lapse::ids[z],b,u,i);
                        int left=0,right=k;
                        int old=key9[opt.j][s[opt.j][i]];
                        diff[old][0]+=p*w[z];
                        if(opt.k<0)continue;
                        while(left<right){
                            int mid=(left+right)/2;
                            if(opt.change(cost[n][order[mid]]))right=mid;
                            else left=mid+1;
                        }
                        diff[old][left]-=p*w[z];
                        diff[key9[opt.k][s[opt.k][i]]][left]+=p*w[z];
                    }
                    Wide uniform=e*p/double(n);
                    for(int x=b;x;x&=x-1){
                        int j=__builtin_ctz(x);
                        diff[key9[j][s[j][i]]][0]+=uniform;
                    }
                }
                Work prob[128];
                for(int j=1;j<=keys;j++){
                    Wide sum={};
                    for(int l=0;l<k;l++)prob[j].p[order[l]]=(sum+=diff[j][l]);
                }
                for(int m:groups[u]){
                    auto &dst=next[t*N+m];
                    for(int x=b;x;x&=x-1){
                        int j=__builtin_ctz(x);
                        auto &src=prev[index9[b^(1<<j)]*N+m];
                        auto &q=prob[key9[j][cards[m][j]]];
#pragma omp simd
                        for(int l=0;l<k;l++)dst.p[l]+=__builtin_convertvector(q.p[l],Narrow)*src.p[l];
                    }
                }
            }
        }
        swap(prev,next);
        cerr<<n<<" "<<omp_get_wtime()<<endl;
    }
    cout<<setprecision(16);
    for(auto &r:prev){for(int j=0;j<k;j++)for(int h=0;h<8;h++)cout<<r.p[j][h]<<" ";cout<<'\n';}
}
