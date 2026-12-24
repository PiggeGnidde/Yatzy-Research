struct Solver{
 int a[15][15],g,bonus,ord[6][15],uppermax=0;
 int hung(int mask,int n,int &up){
 int u[16]={},v[16]={},p[16]={},way[16],idx[16],k=0;
 for(;mask;mask&=mask-1)idx[++k]=__builtin_ctz(mask);
 for(int i=1;i<=n;i++){
 p[0]=i;int j0=0,minv[16];fill(minv,minv+16,9999);int used=0;
 do{
 used|=1<<j0;int i0=p[j0],delta=9999,j1=0;
 for(int j=1;j<=n;j++)if(!(used>>j&1)){
 int cur=-a[i0+14-n][idx[j]]-u[i0]-v[j];
 if(cur<minv[j])minv[j]=cur,way[j]=j0;
 if(minv[j]<delta)delta=minv[j],j1=j;
 }
 for(int j=0;j<=n;j++)if(used>>j&1)u[p[j]]+=delta,v[j]-=delta;else minv[j]-=delta;
 j0=j1;
 }while(p[j0]);
 do{int j1=way[j0];p[j0]=p[j1];j0=j1;}while(j0);
 }
 up=0;for(int j=1;j<=n;j++)if(p[j]+14-n<6)up+=a[p[j]+14-n][idx[j]];
 return v[0];
 }
 void dfs(int j,int mask,int s,int low){
 int top=s;
 for(int i=0;i<=j;i++){int k=0;while(!(mask>>ord[i][k]&1))k++;top+=a[i][ord[i][k]];}
 if(top<63||top+low<=g)return;
 if(j<0){int tmp;g=max(g,s+hung(mask,9,tmp));return;}
 for(int k=0;k<15;k++){int h=ord[j][k];if(!(mask>>h&1))continue;
 int bound=top-a[j][ord[j][0]]+a[j][h];
 if(s+a[j][h]+pref[j]<63||s+a[j][h]+pref[j]+low<=g)break;
 dfs(j-1,mask^(1<<h),s+a[j][h],low);
 }
 }
 int pref[7]={};
 int go(int *h){
 for(int i=0;i<15;i++)for(int j=0;j<15;j++)a[i][j]=pts[i][h[j]];
 int up,raw=hung(32767,15,up);
 if(up>=63)return raw+50;
 for(int i=0;i<6;i++){
 iota(ord[i],ord[i]+15,0);sort(ord[i],ord[i]+15,[&](int x,int y){return a[i][x]>a[i][y];});
 pref[i+1]=pref[i]+a[i][ord[i][0]];
 }
 if(pref[6]<63)return raw;
 g=raw-50;
 int low=0;for(int i=6;i<15;i++)low+=*max_element(a[i],a[i]+15);
 dfs(5,32767,0,low);return g+50;
 }
};
