double V[32768][64];int child[210][6],base[7776],kcode[7776][128];map<array<int,7>,int> ids;vector<array<int,7>> h;int lookup[462];
void gen(array<int,7>a,int n,int lo){
 if(!n){ids[a]=h.size();h.push_back(a);return;}
 for(int j=lo;j<=6;j++){a[j]++;gen(a,n-1,j);a[j]--;}
}
void auditsetup(){
 ifstream("app/dist/client/values.bin",ios::binary).read((char*)V,sizeof(V));
 for(int n=0;n<=5;n++)gen({},n,1);
 for(int i=0;i<210;i++)for(int j=0;j<6;j++){auto a=h[i];a[j+1]++;child[i][j]=ids[a];}
 for(int i=0;i<7776;i++){array<int,7>a;copy(D[i].c,D[i].c+7,a.begin());lookup[base[i]=ids[a]]=i;}
}
double loss[16][3],by[16],freq[16];
void audit(State a,int i,int k1,int i2,int k2,int i3,int j){
 int m=a.m,b=min(a.b,63),n=cnt[m];double d[462]={};
 for(int z=m;z;z&=z-1){
 int l=__builtin_ctz(z);auto w=V[m^(1<<l)];
 for(int q=210;q<462;q++){int p=D[lookup[q]].p[l];d[q]=max(d[q],p+w[l<6?min(63,b+p):b]);}
 }
 int p=D[i3].p[j];double diff=d[base[i3]]-p-V[m^(1<<j)][j<6?min(63,b+p):b];
 by[j]+=diff;freq[j]++;loss[n][0]+=diff;
 for(int r=1;r<=2;r++){
 for(int q=209;q>=0;q--){double s=0;for(int u:child[q])s+=d[u];d[q]=s/6;}
 int x=r==1?i2:i,k=r==1?k2:k1;auto c=h[base[x]];
 for(int u=1;u<=6;u++)c[u]=k>>u&1?(k&128?1:c[u]):0;
 double v=d[ids[c]];
 for(int q=0;q<210;q++)for(int u:child[q])d[u]=max(d[u],d[q]);
 loss[n][r]+=d[base[x]]-v;
 }
}
void report(){
 double sums[3]={};for(int n=15;n>=1;n--){cout<<n<<" ";for(int r=0;r<3;r++)cout<<round(loss[n][r]/N*100)/100<<" ",sums[r]+=loss[n][r];cout<<endl;}
 for(auto x:sums)cout<<x/N<<" ";cout<<endl;for(int j=0;j<15;j++)cout<<j<<":"<<by[j]/N<<" ";cout<<endl;
}
