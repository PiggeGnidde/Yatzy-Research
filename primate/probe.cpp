#include "game.hpp"
struct A {
    unsigned char a;
};
struct Policy{
    A act[3][252];
};
Policy *P[M][64];
int options[252][33],nh[252],roll[210][7776],nr[210];
void prep(){
    setup();
    for(int i=0;i<252;i++){
        int fac[]={
            1,1,2,6,24,120
        };
        for(int k=0;k<210;k++){
            int n=0,f=1;
            for(int j=0;j<6;j++){
                int r=d[i][j]-h[k][j];
                if(r<0){
                    n=-1;
                    break;
                }n+=r;
                f*=fac[r];
            }
            if(n<0)continue;
            for(int r=fac[n]/f;r;r--)roll[k][nr[k]++]=i;
            options[i][nh[i]++]=k;
        }
        options[i][nh[i]++]=210;
    }
}
A choose(double*v,int*idx,int n,double& out){
    int a=0;
    double best=-1;
    for(int l=0;l<n;l++){
        int i=idx[l];
        if(v[i]>best){
            best=v[i];
            a=i;
        }
    }
    out=best;
    return {
        (unsigned char)a
    };
}
double early=0,rival=0;
int signalTurn=16;
// Evaluate bonus probability alongside the utility-optimal action at each node.
double prob[M][64];
void solve(int b,int u){
    if(!P[b][u])P[b][u]=new Policy;
    Policy &p=*P[b][u];
    double w[462],v[211],z[462];
    int ids[15],n=0;
    for(int x=b;x;x&=x-1)ids[n++]=__builtin_ctz(x);
    for(int i=0;i<252;i++){
        for(int l=0;l<n;l++){
            int j=ids[l],q=s[j][i];
            int turn=16-n;
            double reward=q;
            if(j<6 && u<63 && u+q>=63)reward+=early*(15-turn);
            if(j==14 && q && turn>=signalTurn)reward+=rival;
            v[j]=reward+V[b^(1<<j)][min(63,u+(j<6?q:0))];
        }
        p.act[0][i]=choose(v,ids,n,w[210+i]);
        int j=p.act[0][i].a;
        z[210+i]=prob[b^(1<<j)][min(63,u+(j<6?s[j][i]:0))];
    }
    for(int r=1;r<=3;r++){
        for(int l=209;l>=0;l--){
            int k=ord[l],*a=down[k];
            z[k]=(z[a[0]]+z[a[1]]+z[a[2]]+z[a[3]]+z[a[4]]+z[a[5]])/6;
            v[k]=w[k]=(w[a[0]]+w[a[1]]+w[a[2]]+w[a[3]]+w[a[4]]+w[a[5]])/6;
        }
        if(r==3){
            V[b][u]=w[0];
            prob[b][u]=z[0];
            return;
        }
        for(int i=0;i<252;i++){
            v[210]=w[i+210];
            p.act[r][i]=choose(v,options[i],nh[i],w[i+210]);
            int k=p.act[r][i].a;
            if(k!=210)z[i+210]=z[k];
        }
    }
}
// After eight turns, average uniformly over compatible lower masks.
void parExperiment(){
    prep();
    prob[0][63]=1;
    cout<<"utility,open_upper_mask,par,masks,p_bonus,remaining_score,min_p,max_p\n";
    for(int bonus:{50,25,10,0}){
        V[0][63]=bonus;
        for(int n=1;n<=7;n++){
#pragma omp parallel for schedule(dynamic,4)
            for(int b=1;b<M;b++)if(__builtin_popcount(b)==n)
                for(auto x=ok[b];x;x&=x-1)solve(b,__builtin_ctzll(x));
        }
        for(int a:{7,3,56})for(int plus:{0,3,4,5,6,9,10,11}){
            int u=63+plus;
            for(int j=0;j<6;j++)if(a>>j&1)u-=3*(j+1);
            if(u>63)continue;
            double sum=0,score=0,lo=1,hi=0;
            int count=0;
            for(int b=a;b<M;b+=64){
                if(__builtin_popcount(b)!=7||!(ok[b]>>u&1))continue;
                double p=prob[b][u];
                sum+=p;
                score+=V[b][u]+(50-bonus)*p;
                lo=min(lo,p);
                hi=max(hi,p);
                count++;
            }
            if(count)cout<<bonus<<","<<a<<","<<plus<<","<<count<<","<<sum/count
                         <<","<<score/count<<","<<lo<<","<<hi<<"\n";
        }
    }
}
int main(int argc,char**argv){
    if(argc==2 && string(argv[1])=="par"){parExperiment();return 0;}
    if(argc==4||argc==5){
        early=stod(argv[1]);
        rival=stod(argv[2]);
        signalTurn=stoi(argv[3]);
    }
    else if(argc!=1)return 1;
    if(early<0||rival<0||signalTurn<1||signalTurn>16)return 1;
    prep();
    if(argc==5)V[0][63]=stod(argv[4]);
    for(int n=1;n<=15;n++){
#pragma omp parallel for schedule(dynamic,4)
        for(int b=1;b<M;b++)if(__builtin_popcount(b)==n)for(auto x=ok[b];x;x&=x-1)solve(b,__builtin_ctzll(x));
    }
    cout<<setprecision(10)<<"objective "<<V[M-1][0]<<" large "<<V[1<<11][0]<<" yatzy "<<V[1<<14][0]<<endl;
    const int N=1000000;
    long long count[16][2]={},total=0,bonus=0,when=0,yatzy=0;
    mt19937 gen(4288);
    for(int game=0;game<N;game++){
        int b=M-1,u=0,score=0;
        bool got=false;
        for(int n=15;n;n--){
            auto&p=*P[b][u];
            int k=0,i=0;
            for(int r=2;r>=0;r--){
                i=roll[k][(uint64_t(gen())*nr[k])>>32];
                if(!r)break;
                k=p.act[r][i].a;
                if(k==210)break;
            }
            int j=p.act[0][i].a,q=s[j][i];
            if((b&18432)==18432 && !s[11][i]&&!s[14][i]&&(j==11||j==14))count[n][j==14]++;
            if(j<6){
                if(u<63&&u+q>=63){
                    bonus++;
                    when+=16-n;
                    score+=50;
                }u=min(63,u+q);
            }
            score+=q;
            got|=j==14&&q;
            b^=1<<j;
        }
        total+=score;
        yatzy+=got;
    }
    cout<<"score "<<double(total)/N<<" bonus "<<double(bonus)/N<<" turn_given_bonus "<<double(when)/bonus<<" yatzy "<<double(yatzy)/N<<"\nopen scratch_large scratch_yatzy\n";
    for(int n=2;n<=15;n++)cout<<n<<" "<<count[n][0]<<" "<<count[n][1]<<"\n";
}
