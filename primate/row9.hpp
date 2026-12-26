// Minimum cost at which a policy would switch from a scratch to a positive entry.
struct E9 {double lower,upper,bonus;};
E9 ev9[2][M][64];
unsigned char permitted9[64][10][64][252];
int y9;
void load9(const char* path,int y){
    y9=y;
    ifstream f(path,ios::binary);
    f.read((char*)permitted9,sizeof(permitted9));
    f.read((char*)ev9,sizeof(ev9));
    if(!f || f.peek()!=EOF)throw runtime_error("invalid table");
}
struct Options9{
    int j=-1,k=-1;
    double fixed=0,lo=0,hi=0,bonus=0;
    bool change(double c)const{
        if(k<0 || c==0)return false;
        double v=fixed+(lo-c)+bonus;
        return hi>v || (hi==v && k<j);
    }
};
Options9 options9(int z,int b,int u,int i){
    Options9 a;
    a.j=policy(z,b,u).act[0][i];
    if(s[a.j][i])return a;
    auto &ev=ev9[z==3];
    E9 prev=ev[b^(1<<a.j)][u];
    a.lo=prev.lower;
    a.fixed=prev.upper;a.bonus=50*prev.bonus;
    int mask=permitted9[b&63][__builtin_popcount(b>>6)][u][i];
    int opts=z==3?b:((mask&63)|((mask&64)?(b&~63):0));
    for(int x=opts;x;x&=x-1){
        int j=__builtin_ctz(x),q=s[j][i];
        if(!q)continue;
        E9 v=ev[b^(1<<j)][min(63,u+(j<6?q:0))];
        if(j<6)v.upper+=q;
        else v.lower+=(j==14?y9:q);
        double value=v.upper+v.lower+50*v.bonus;
        if(a.k<0 || value>a.hi){a.k=j;a.hi=value;}
    }
    return a;
}
