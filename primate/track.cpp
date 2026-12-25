#include "model.hpp"
F playlog(mt19937&g){
    F ll={};
    int b=M-1,u=0;
    while(b){
        int n=__builtin_popcount(b);
        F w[462],v[2][211],values[15][51];
        int ids[15],ns=0;
        for(int x=b;x;x&=x-1){
            int j=__builtin_ctz(x),c=b^(1<<j);
            ids[ns++]=j;
            F shift={};
            if(j==13)shift=C*(-(n-1.f)/14);
            for(int q=0;q<=(j<6?(j+1)*5:0);q+=j+1)values[j][q]=disc*table[c][U(c,u+q)]+shift+float(q);
            if(j>=6)for(int q=1;q<=50;q++)values[j][q]=values[j][0]+(j==14?Y:F{}+float(q));
        }
        for(int i=0;i<252;i++){
            F mx=values[ids[0]][s[ids[0]][i]];
            for(int l=1;l<ns;l++){
                int j=ids[l];
                mx=_mm512_max_ps(mx,values[j][s[j][i]]);
            }
            w[210+i]=mx;
        }
        for(int r=0;r<2;r++){
            for(int l=209;l>=0;l--){
                int k=ord[l],*a=down[k];
                v[r][k]=w[k]=(w[a[0]]+w[a[1]]+w[a[2]]+w[a[3]]+w[a[4]]+w[a[5]])*(1.f/6);
            }
            if(!r)for(int l=1;l<462;l++){
                int k=ord[l];
                for(int j=0;j<nn[k];j++)w[k]=_mm512_max_ps(w[k],w[up[k][j]]);
            }
        }
        auto choose=[&](F *q,int nn){
            F mx=q[0],probs[33],den={};
            for(int l=1;l<nn;l++)mx=_mm512_max_ps(mx,q[l]);
            for(int l=0;l<nn;l++)den+=(probs[l]=expo((q[l]-mx)*inv));
            float sample=(g()*.00000000023283064365386962890625)*den[0];
            int win=0;
            while(win<nn-1&&sample>=probs[win][0])sample-=probs[win++][0];
            F p=probs[win]/den;
            for(int l=0;l<16;l++)ll[l]+=logf(p[l]);
            return win;
        };
        int k=0,i=-1;
        F opts[33];
        for(int r=1;r>=0;r--){
            i=roll[k][(uint64_t(g())*nr[k])>>32];
            F mx=values[ids[0]][s[ids[0]][i]];
            for(int l=1;l<ns;l++){
                int j=ids[l];
                mx=_mm512_max_ps(mx,values[j][s[j][i]]);
            }
            v[r][210]=r?w[210+i]:mx;
            for(int l=0;l<nh[i];l++)opts[l]=v[r][holds[i][l]];
            k=holds[i][choose(opts,nh[i])];
            if(k==210)break;
        }
        if(k!=210)i=roll[k][(uint64_t(g())*nr[k])>>32];
        for(int l=0;l<ns;l++)opts[l]=values[ids[l]][s[ids[l]][i]];
        int j=ids[choose(opts,ns)];
        if(j<6)u=min(63,u+s[j][i]);
        b^=1<<j;
    }
    return ll;
}
int main(){
    prep();
    double t=omp_get_wtime();
    for(int block=0;nextBlock();block++){
        vector<array<float,16>> result(10000);
#pragma omp parallel for schedule(dynamic,16)
        for(int l=0;l<(int)result.size();l++){
            mt19937 gen(231890+l);
            F y=playlog(gen);
            for(int j=0;j<16;j++)result[l][j]=y[j];
        }
        for(int j=0;j<16;j++){
            for(auto& x:result)cout<<setprecision(10)<<x[j]<<" ";
            cout<<endl;
        }
    }
}
