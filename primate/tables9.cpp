// Export continuation utilities for A and B plus B's admissible row masks.
#define main priority_main
#include "priority.cpp"
#undef main
int main(int argc,char** argv){
    if(argc!=3)return 1;
    subjectiveY=stoi(argv[1]);
    setup();
    ways[0][0][63]=1;
    ev[0][63].bonus=1;
    for(int k=0;k<462;k++){
        int n=k>=210?5:accumulate(h[k].begin(),h[k].end(),0);
        scaleBy[k]=1;
        while(n--)scaleBy[k]*=6;
    }
    threshold=0;
    for(int n=1;n<=15;n++){
#pragma omp parallel for schedule(dynamic,1)
        for(int a=0;a<64;a++){
            int l=n-__builtin_popcount(a);
            if(l>=0 && l<=9)for(auto x=ok[a|(M-64)];x;x&=x-1)
                primary(a,l,__builtin_ctzll(x));
        }
    }
    ofstream out(argv[2],ios::binary);
    for(auto &a:allowed)for(auto &l:a)for(auto &u:l)
        out.write((char*)u.rows,252);
    mpz_class denom;
    mpz_ui_pow_ui(denom.get_mpz_t(),6,225);
    run<POINTS>(ways[63][9][0].get_d()/denom.get_d());
    out.write((char*)ev,sizeof(ev));
    run<STANDARD>(0);
    out.write((char*)ev,sizeof(ev));
    out.close();
    return !out;
}
