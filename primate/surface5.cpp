#define SURFACE
#include "mixture.cpp"

struct Stats {Batch score,prob;};
Stats continuation[M][64];
Batch weight[4];
void value(int b,int u){
    Stats w[462],end[252];
    const Policy *pol[4];
    for(int z=0;z<4;z++)pol[z]=&policy(z,b,u);
    for(int i=0;i<252;i++){
        Stats v={};
        for(int z=0;z<4;z++){
            int j=pol[z]->act[0][i],q=s[j][i];
            auto &t=continuation[b^(1<<j)][min(63,u+(j<6?q:0))];
            v.score+=weight[z]*(t.score+double(q));
            v.prob+=weight[z]*t.prob;
        }
        end[i]=w[210+i]=v;
    }
    for(int r=1;r<=3;r++){
        for(int t=209;t>=0;t--){
            int k=ord[t];
            Stats sum={};
            for(int child:down[k]){
                sum.score+=w[child].score;
                sum.prob+=w[child].prob;
            }
            w[k]={sum.score*(1./6),sum.prob*(1./6)};
        }
        if(r==3)break;
        for(int i=0;i<252;i++){
            Stats v={};
            for(int z=0;z<4;z++){
                int k=pol[z]->act[r][i];
                auto &t=k==210?end[i]:w[k];
                v.score+=weight[z]*t.score;
                v.prob+=weight[z]*t.prob;
            }
            w[i+210]=v;
        }
    }
    continuation[b][u]=w[0];
}
int main(){
    initCache();
    continuation[0][63].prob=Batch{}+1.;
    cout<<setprecision(11)<<"A,B,C,B_lower,mean,p_bonus"<<endl;
    while(cin>>ws&&!cin.eof()){
        for(int i=0;i<8;i++){
            double sum=0;
            for(int z:{3,1,2,0}){
                if(!(cin>>weight[z][i])||weight[z][i]<0)return 1;
                sum+=weight[z][i];
            }
            if(abs(sum-1)>1e-10)return 1;
        }
        for(int n=1;n<=15;n++){
#pragma omp parallel for schedule(dynamic,8)
            for(int b=1;b<M;b++)if(__builtin_popcount(b)==n)
                for(auto x=ok[b];x;x&=x-1)value(b,__builtin_ctzll(x));
        }
        auto &v=continuation[M-1][0];
        for(int i=0;i<8;i++){
            for(int z:{3,1,2,0})cout<<weight[z][i]<<",";
            cout<<v.score[i]+50*v.prob[i]<<","<<v.prob[i]<<endl;
        }
    }
}
