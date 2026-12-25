#include "game.hpp"
// Count a constructive subset of pairwise distinct compressed states.
// Each row has probe hands on which no later lower row can score.
using Hand=array<int,252>;
vector<int> probes[15],choices[15];
int order[]={13,6,7,8,9,12,10,11,14};
long long countLower(int pos,const Hand& f){
    int j=order[pos],cut=0;
    for(int i:probes[j])cut=max(cut,s[j][i]-f[i]);
    // Open and closed-at-maximum are different masks. Both add zero.
    int n=lower_bound(choices[j].begin(),choices[j].end(),cut)-choices[j].begin();
    if(pos>=5){
        // House, both straights and Yatzy have disjoint support.
        return (n+2)*(pos==8?1:countLower(pos+1,f));
    }
    long long t=2*countLower(pos+1,f);
    for(int k=0;k<n;k++){
        Hand g=f;
        for(int i=0;i<252;i++)g[i]=max(g[i],s[j][i]-choices[j][k]);
        t+=countLower(pos+1,g);
    }
    return t;
}
int main(){
    setup();
    long long raw=1;
    for(int j=0;j<15;j++){
        set<int> q(s[j],s[j]+252);
        choices[j].assign(q.begin(),q.end());
        raw*=q.size()+1;
    }
    for(int i=0;i<252;i++)for(int k=8;k>=0;k--)if(s[order[k]][i]){
        probes[order[k]].push_back(i);break;
    }
    int multiplicity[6]={};
    for(int z=0;z<117649;z++){
        int r=z,total=0,available=0,minimum=5;
        for(int j=1;j<=6;j++,r/=7){
            int n=r%7;
            if(n==6)available+=5*j;
            else{total+=n*j;minimum=min(minimum,n);}
        }
        // Every closed upper value is recoverable on five of that face.
        if(total<63 && total+available>=63)multiplicity[minimum]++;
    }
    long long sum=0;
    for(int n=0;n<6;n++){
        Hand f{};
        for(int i=0;i<252;i++)for(int j=0;j<6;j++)
            f[i]=max(f[i],s[j][i]-n*(j+1));
        long long t=countLower(0,f);
        cout<<n<<" "<<multiplicity[n]<<" "<<t<<" "<<t*multiplicity[n]<<endl;
        sum+=t*multiplicity[n];
    }
    cout<<"distinct_at_least "<<sum<<" raw "<<raw<<endl;
}
