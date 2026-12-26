// Posterior-free predictive check. Use weights fixed by the training sample.
#define SURFACE
#include "mixture.cpp"
#ifdef V9
#include "row9.hpp"
double schedule9[15];
#endif
vector<int> rolls6[210],holds6[252];
void dice(){
    int fac[]={1,1,2,6,24,120};
    for(int i=0;i<252;i++){
        for(int k=0;k<210;k++){
            int n=0,f=1;
            for(int j=0;j<6;j++){
                int r=d[i][j]-h[k][j];
                if(r<0){n=-1;break;}
                n+=r;
                f*=fac[r];
            }
            if(n<0)continue;
            for(int r=fac[n]/f;r;r--)rolls6[k].push_back(i);
            holds6[i].push_back(k);
        }
        holds6[i].push_back(210);
    }
}
void simulate6(double a,double beta,double eps,int N){
    long long rows[15]={},zeros[15]={},opening=0;
    long long turns[15]={},first3=0,first5=0;
    long long total=0,squares=0,bonus=0,yatzy=0,chance=0;
#pragma omp parallel reduction(+:total,squares,bonus,yatzy,chance,rows[:15],zeros[:15],opening,turns[:15],first3,first5)
    {
        mt19937 gen(78291+omp_get_thread_num());
        auto sample=[&](size_t n){return (gen()*uint64_t(n))>>32;};
        auto draw=[&](){
            double r=gen()*0x1p-32;
            if(r<eps)return -1;
            if(r<eps+(1-eps)*(1-a))return 3;
            return r<1-(1-eps)*a*beta?1:2;
        };
#pragma omp for schedule(static)
        for(int n=0;n<N;n++){
            int b=M-1,u=0,score=0;
#ifdef V9
            bool seen=false;
#endif
            while(b){
                int k=0,i=0;
                for(int r=2;r>=0;r--){
                    i=rolls6[k][sample(rolls6[k].size())];
                    if(!r)break;
                    int z=draw();
                    k=z<0?holds6[i][sample(holds6[i].size())]:policy(z,b,u).act[r][i];
                    if(k==210)break;
                }
                int z=draw(),j;
                if(z<0){
                    int x=b;
                    for(int t=sample(__builtin_popcount(b));t;t--)x&=x-1;
                    j=__builtin_ctz(x);
                }else j=policy(z,b,u).act[0][i];
#ifdef V9
                int turn=15-__builtin_popcount(b);
                if(z>=0 && !s[j][i]){
                    auto opt=options9(z,b,u,i);
                    if(opt.change(schedule9[turn]))j=opt.k;
                }
                if(!s[j][i] && !seen){ first3+=turn<3;first5+=turn<5;seen=true; }
                turns[turn]+=!s[j][i];
#endif
                int q=s[j][i];
                score+=q;
                rows[j]+=q;
#ifdef V8
                if(!q){zeros[j]++;opening+=(b==M-1);}
#endif
                if(j<6)u=min(63,u+q);
                if(j==14 && q)yatzy++;
                if(j==13)chance+=q;
                b^=1<<j;
            }
            if(u==63){score+=50;bonus++;}
            total+=score;
            squares+=score*score;
        }
    }
    double mu=double(total)/N;
    cout<<a<<" "<<beta<<" "<<eps<<" "<<mu<<" "<<sqrt(double(squares)/N-mu*mu)
        <<" "<<double(bonus)/N<<" "<<double(yatzy)/N<<" "<<double(chance)/N;
#ifdef V7
    for(auto x:rows)cout<<" "<<double(x)/N;
#ifdef V8
    for(auto x:zeros)cout<<" "<<double(x)/N;
    cout<<" "<<double(opening)/N;
#endif
#endif
#ifdef V9
    cout<<" "<<double(first3)/N<<" "<<double(first5)/N;
    for(auto count:turns)cout<<" "<<double(count)/N;
#endif
    cout<<endl;
}
int main(int argc,char **argv){
    initCache();
    dice();
    int N=argc>=2?stoi(argv[1]):200000;
    double a,b,e;
    cout<<setprecision(8)<<"alpha beta epsilon mean sd pBonus pYatzy meanChance";
#ifdef V7
    cout<<" ones twos threes fours fives sixes pair twoPairs trips quads small large house chance yatzy";
#endif
#ifdef V8
    for(int j=0;j<15;j++)cout<<" zero"<<j;
    cout<<" openingZero";
#endif
#ifdef V9
    if(argc!=6)return 1;
    load9(argv[2],stoi(argv[3]));
    cout<<" first3 first5";
    for(int t=1;t<=15;t++)cout<<" turn"<<t;
    cout<<endl;
    a=stod(argv[4]);b=0;e=stod(argv[5]);
    while(cin>>schedule9[0]){
        for(int i=1;i<15;i++)if(!(cin>>schedule9[i]))return 1;
#else
    cout<<endl;
    while(cin>>a>>b>>e){
#endif
        if(min({a,b,e})<0||max({a,b,e})>1||N<=0)return 1;
        simulate6(a,b,e,N);
    }
}
