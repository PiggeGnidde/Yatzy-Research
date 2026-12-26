// Couple opening decisions under identical roll and policy draws.
// The second policy cache may change scoring actions only.
#define SWITCH8
#include "lapse.cpp"
int main(int argc,char** argv){
    if(argc!=6)return 1;
    double a=stod(argv[3]),b=stod(argv[4]),e=stod(argv[5]);
    if(min({a,b,e})<0||max({a,b,e})>1)return 2;
    double w[]={(1-e)*(1-a),(1-e)*a*(1-b),(1-e)*a*b,e};
    setenv("YATZY_CACHE",argv[1],1);
    lapse::prepare();
    lapse::Transition t;
    t.build(M-1,0);
    ifstream f(argv[2],ios::binary|ios::ate);
    if(f.tellg()!=streamoff(4ull*states*sizeof(Policy)))return 3;
    Policy alt[3];
    for(int z=0;z<3;z++){
        int id=lapse::ids[z];
        f.seekg(((id+1LL)*states-1)*sizeof(Policy));
        f.read((char*)&alt[z],sizeof(Policy));
        if(!f||memcmp(&alt[z].act[1],&policy(id,M-1,0).act[1],2*sizeof(alt[z].act[1])))return 4;
    }
    cout<<"hand,before,after,probability\n"<<setprecision(16);
    double total=0;
    for(int i=0;i<252;i++){
        double p=0;
        for(int r=0;r<4;r++)for(int k=0;k<4;k++)p+=w[r]*w[k]*t.p[r][i][k];
        total+=p;
        for(int z=0;z<3;z++){
            int old=policy(lapse::ids[z],M-1,0).act[0][i],now=alt[z].act[0][i];
            if(old==now||w[z]==0)continue;
            if(s[old][i]!=0||s[now][i]==0)return 5;
            for(int j=0;j<6;j++)for(int k=0;k<d[i][j];k++)cout<<j+1;
            cout<<","<<old<<","<<now<<","<<p*w[z]<<"\n";
        }
    }
    return abs(total-1)>1e-10;
}
