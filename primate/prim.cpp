#include "model.hpp"
struct Card{
    unsigned char x[16];
};
void play(int a,Card& card,mt19937 &g){
    int b=M-1,u=0;
    auto sample=[&](float x){
        return x+gum[g()>>16]*noise[a];
    };
    for(int n=15;n;n--){
        auto &table=plan(b,u);
        float w[462],v[2][211],p[15][51];
        for(int x=b;x;x&=x-1){
            int j=__builtin_ctz(x),c=b^(1<<j);
            float shift=j==13?C[a]*(-(n-1.f)/14):0;
            for(int q=0;q<=(j<6?(j+1)*5:0);q+=j+1)p[j][q]=disc[a]*table[c][U(c,u+q)][a]+shift+q;
            if(j>=6)for(int q=1;q<=50;q++)p[j][q]=p[j][0]+(j==14?Y[a]:q);
            for(int i=0;i<252;i++){
                float y=p[j][s[j][i]];
                w[i+210]=x==b?y:max(w[i+210],y);
            }
        }
        int k=0,i=-1;
        for(int r=0;r<2;r++){
            for(int l=209;l>=0;l--){
                int z=ord[l],*t=down[z];
                v[r][z]=w[z]=(w[t[0]]+w[t[1]]+w[t[2]]+w[t[3]]+w[t[4]]+w[t[5]])*(1.f/6);
            }
            if(!r)for(int l=1;l<462;l++){
                int z=ord[l];
                for(int j=0;j<nn[z];j++)w[z]=max(w[z],w[up[z][j]]);
            }
        }
        for(int r=1;r>=0;r--){
            i=roll[k][(uint64_t(g())*nr[k])>>32];
            float best=-1e9;
            v[r][210]=r?w[210+i]:-1e9;
            if(!r)for(int x=b;x;x&=x-1){
                int j=__builtin_ctz(x);
                v[r][210]=max(v[r][210],p[j][s[j][i]]);
            }
            for(int l=0;l<nh[i];l++){
                int z=holds[i][l];
                float value=sample(v[r][z]);
                if(value>best){
                    best=value;
                    k=z;
                }
            }
            if(k==210)break;
        }
        if(k!=210)i=roll[k][(uint64_t(g())*nr[k])>>32];
        float best=-1e9;
        int winner=__builtin_ctz(b);
        for(int x=b;x;x&=x-1){
            int j=__builtin_ctz(x);
            float val=sample(p[j][s[j][i]]);
            if(val>best){
                best=val;
                winner=j;
            }
        }
        int q=s[winner][i];
        card.x[winner]=q;
        if(winner==13)card.x[15]=16-n;
        if(winner<6)u=min(63,u+q);
        b^=1<<winner;
    }
}
int main(int argc,char**argv){
    if(argc<3||argc>4||atoi(argv[1])<=0)return 1;
    prep();
    int N=atoi(argv[1]);
    ofstream out(argv[2],ios::binary);
    if(!out)return 1;
    double t=omp_get_wtime();
    for(int block=0;nextBlock();block++){
        cerr<<block<<" dp "<<omp_get_wtime()-t<<" "<<table[M-1][0][0]<<endl;
        vector<Card> cards(16*N);
#pragma omp parallel for schedule(dynamic,64)
        for(int l=0;l<16*N;l++){
            mt19937 gen(12318+l+block*16*N+(argc>3?atoi(argv[3]):0));
            play(l/N,cards[l],gen);
        }
        out.write((char*)cards.data(),cards.size()*sizeof(Card));
        out.flush();
        cerr<<"sim "<<omp_get_wtime()-t<<endl;
    }
}
