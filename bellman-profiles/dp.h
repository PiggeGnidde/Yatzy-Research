double V[32768][64];int child[210][6],base[7776],kcode[7776][128];map<array<int,7>,int> ids;vector<array<int,7>> h;int lookup[462];
void gen(array<int,7>a,int n,int lo){
 if(!n){ids[a]=h.size();h.push_back(a);return;}
 for(int j=lo;j<=6;j++){a[j]++;gen(a,n-1,j);a[j]--;}
}
void auditsetup(){
 ifstream("dist/values.bin",ios::binary).read((char*)V,sizeof(V));
 for(int n=0;n<=5;n++)gen({},n,1);
 for(int i=0;i<210;i++)for(int j=0;j<6;j++){auto a=h[i];a[j+1]++;child[i][j]=ids[a];}
 for(int i=0;i<7776;i++){array<int,7>a;copy(D[i].c,D[i].c+7,a.begin());lookup[base[i]=ids[a]]=i;}
}
