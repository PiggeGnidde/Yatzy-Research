#include HEADER
float soft(float *a,int n){float z=*max_element(a,a+n),s=0;for(int i=0;i<n;i++)s+=a[i]=expf(a[i]-z);return 1/s;}
State dataS[1500000];
void tr(mt19937 &rng,Params &g,float inv){
 auto [m,r,pad]=dataS[rng()%1500000];Ctx c;c.initC(m,r);float t[O]={},dv[O]={},v[O];teach(m,r,t);bool used[O]={};Cell cells[O];int seen[O],cnt=0;
 for(int rep=0;rep<2;rep++){
 int j=roll(0,rng);
 for(int k=2;k>=0;k--){
 float a[48],b[48],y[48];int ix[48];int n=actions(m,j,k,ix,y);
 for(int i=0;i<n;i++){int l=ix[i];if(!used[l]){v[l]=cells[l].eval(c,l);seen[cnt++]=l;used[l]=1;}a[i]=(t[l]+y[i])*inv;b[i]=(v[l]+y[i])*inv;}
 int best=ix[max_element(a,a+n)-a];float p=soft(a,n),q=soft(b,n);
 for(int i=0;i<n;i++)dv[ix[i]]+=q*b[i]-p*a[i];
 if(best>=420)break;j=roll(best%210,rng);
 }}
 for(int i=0;i<cnt;i++){int l=seen[i];if(abs(dv[l])>1e-7f)cells[l].grad(dv[l],g);}
}
Params M,R;
float level(float v,int bits,int style){
 // Formulas shared across all architectures
 constexpr float grids[][8]={{0,1,2.5,5,9,15,25,43},{0,1,2,4,8,16,32,64},{0,.75f,1.75f,3.5f,6,10,16,30}};
 constexpr float tri[][4]={{0,3,9,25},{0,2,8,32},{0,2.5f,7,19}};
 const float *g=bits==4?grids[style]:tri[style];
 int i=0;float a=abs(v)*16;
 while(i+1<(1<<(bits-1)) && a>(g[i]+g[i+1])*.5f)i++;
 return copysignf(g[i]/16,v);
}
int main(int argc,char**argv){
 beginGame();readV();
 int steps=atoi(argv[1]);string file=argv[2];int seed=atoi(argv[3]);
 int shape[3]={atoi(argv[5]),atoi(argv[6]),atoi(argv[7])},prec[3]={atoi(argv[8]),atoi(argv[9]),4},style=atoi(argv[10]);
 int batch=atoi(argv[11]);int testN=atoi(argv[12]);
 bool on[3][64];memset(on,1,sizeof on);
 if(steps>0){
 if(fread(dataS,sizeof(State),1500000,fopen("data","rb"))!=1500000)abort();
 if(fread(&W,1,sizeof W,fopen(argv[4],"rb"))!=sizeof W)abort();
 float* b=(float*)&W,*p=(float*)&M,*q=(float*)&R;
 static bool frozen[N];mt19937 rng(seed);
 auto kill=[&](int i){b[i]=0;frozen[i]=true;};
 for(int step=1;step<=steps;step++){
 float ph=float(step)/steps,lr=.0026f*(.08f+.92f*min(1.f,(1-ph)*1.8f));
 Params g={};for(int j=0;j<batch;j++)tr(rng,g,1.6f);
 for(int i=0;i<N;i++){if(frozen[i])continue;float d=((float*)&g)[i]/batch;
 p[i]=.9f*p[i]+.1f*d;q[i]=.999f*q[i]+.001f*d*d;b[i]-=lr*p[i]/(sqrtf(q[i])+1e-7f);}
 if(step%10!=0&&step!=steps)continue;
 if(ph<.43){
 for(int layer=0;layer<=2;layer++){
 int L=layer?H:F;
 int target=L-round((L-shape[layer])*(1-pow(max(0.f,1.f-ph/.40f),1.6f)));
 vector<pair<float,int>> order;
 for(int u=0;u<L;u++)if(on[layer][u]){
 double cost=0;
 auto add=[&](int i){cost+=abs(b[i])*sqrtf(q[i]+1.e-14f);};
 if(layer==0){for(int j=0;j<H;j++)add(u*H+j);}
 if(layer==1){for(int j=0;j<F;j++)add(j*H+u);for(int j=0;j<H;j++)add(F*H+u*H+j);}
 if(layer==2){for(int j=0;j<H;j++)add(F*H+j*H+u);add(N-H+u);}
 order.emplace_back(cost,u);}
 sort(order.begin(),order.end());
 for(int i=0;i<int(order.size())-target;i++){
 int u=order[i].second;on[layer][u]=false;
 if(layer==0)for(int j=0;j<H;j++)kill(u*H+j);
 if(layer==1){for(int j=0;j<F;j++)kill(j*H+u);for(int j=0;j<H;j++)kill(F*H+u*H+j);}
 if(layer==2){for(int j=0;j<H;j++)kill(F*H+j*H+u);kill(N-H+u);}
 }}}
 if(ph>=.43f){
 vector<pair<float,int>> order;
 for(int i=0;i<N;i++)if(!frozen[i]){
 float v=b[i],l=level(v,prec[(i>=F*H)+(i>=(F+H)*H)],style);
 order.emplace_back(-abs(v)*powf(q[i]+1.e-12f,.25f)/(1+abs(v-l)/(.01f+abs(v))),i);}
 sort(order.begin(),order.end());
 int target=round((shape[0]*shape[1]+(shape[1]+1)*shape[2])*pow(max(0.f,(1.f-ph)/.57f),1.48f));
 for(int i=0;i<int(order.size())-target;i++){
 int u=order[i].second;frozen[u]=true;b[u]=level(b[u],prec[(u>=F*H)+(u>=(F+H)*H)],style);}
 }}
 auto f=fopen(file.c_str(),"wb");fwrite(&W,1,sizeof W,f);fclose(f);
 ofstream mask(file+".mask");for(int l=0;l<3;l++){for(int i=0;i<(l?H:F);i++)if(on[l][i])mask<<i<<" ";mask<<endl;}
 }else if(fread(&W,1,sizeof W,fopen(argv[4],"rb"))!=sizeof W)abort();
 int n=testN;
 double s=0,s2=0,l[3]={};
 #pragma omp parallel for reduction(+:l[:3],s,s2)
 for(int g=0;g<n;g++){
 mt19937 rng(atoi(argv[13])+g);int m=32767,r=63;double loss[3]={};float t[O]={},v[O]={};Ctx c;Cell cell;
 for(int d=0;d<15;d++){int j=roll(0,rng);teach(m,r,t);c.initC(m,r);
 for(int k=2;k>=0;k--){
 int ix[48];float y[48];int na=actions(m,j,k,ix,y);
 for(int i=0;i<na;i++)v[ix[i]]=cell.eval(c,ix[i]);
 int u=pick(m,j,k,v,t,loss+k,rng);if(u<0){int i=-1-u;if(i<6)r=max(0,r-score[i][j]);m^=1<<i;break;}j=u;}
 }double a=0;for(int k=0;k<3;k++)a+=loss[k],l[k]+=loss[k];s+=a;s2+=a*a;
 }
 printf("%s %d %.6f %.6f %.6f %.6f %.6f\n",file.c_str(),n,V[32767][63]-s/n,sqrt((s2/n-s*s/n/n)/n),l[2]/n,l[1]/n,l[0]/n);fflush(stdout);
 }
