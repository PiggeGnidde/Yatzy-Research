const bits=(x,n)=>Array.from({length:n},(_,i)=>Math.floor(x/2**i)%2),clip=(x,l,h)=>Math.max(l,Math.min(x,h)),signed=x=>x<<11>>11
function activate(a){
 let v=signed(a),x=v<0?~v:v
 let delta=v<0?(x<15?113:x<87?86:x<368?60:x<511?16:0):(x<32?112:x<73?103:x<124?84:x<169?71:x<209?63:x<248?56:x<287?49:x<323?45:x<358?42:x<393?39:x<427?37:x<462?34:x<497?31:x<512?29:0)
 return clip(signed((v<0?v>>4:v)+delta+16)>>5,-2048,2047)
}
function scores(d){
 let u=Array(7).fill(0);for(let v of d)u[v]++
 let top=n=>u.findLastIndex(y=>y>=n),p=top(2),q=u.slice(0,Math.max(0,p)).findLastIndex(y=>y>=2),s=d.reduce((a,b)=>a+b,0)
 return [...u.slice(1).map((v,i)=>v*(i+1)),Math.max(0,2*p),q>0?2*(p+q):0,Math.max(0,3*top(3)),Math.max(0,4*top(4)),u.slice(1,6).every(Boolean)?15:0,u.slice(2).every(Boolean)?20:0,top(3)>0&&q>0?s:0,s,top(5)>0?50:0]
}
function decide(d,mask,upper,rolls){
 let m=bits(mask,15),rows=m.reduce((a,b)=>a+b),r=Math.max(0,63-upper),ww=m.slice(0,6).reduce((a,b,i)=>a+(i+1)*b,0),mar=6*ww-2*r+1,live=r>0&&r<=5*ww,first=rolls===2,score=scores(d)
 let best=-1000000,tie=0,choice
 for(let action=rolls?0:32;action<=46;action++){
  let wr=action>=32,c=action&15,ff=c+1
  if(action===31||wr&&!m[c])continue
  let u=Array(7).fill(0),x=Array(64).fill(0),s=0,n=0,k=0,l=0,f=0,g=0,sm=0,lc=0,hits=0,tot=0,ta=0,tb=0,mult,twos
  d.forEach((v,j)=>{if(wr||action>>j&1){u[v]++;n++;s+=v}})
  let norm=(a,b)=>clip(a*(b>>4),-1024,1024)*2
  let h=r===0?2048:!live?-2048:norm(mar,recip(mask&63))
  x.splice(0,15,1024,tenth(rows),divn(rows),root(mask&63),h,live*1024,...m.slice(6).map(v=>1024*v))
  for(let i=1;i<=6;i++)if(u[i]){
   let y=u[i];if(y>=k){g=f;l=k;k=y;f=i}else if(y>=l){g=i;l=y}
  }
  for(let i=1;i<=6;i++)if(u[i]&&m[i-1]){
   let y=u[i],b=recip((mask&63)&~(1<<(i-1))),a1=norm(mar+2*(y-1)*i,b)-h,a2=norm(mar+2*(y-2)*i,b)-h
   x[59]+=(y>=2)*1024;hits+=y;tot+=i*y;sm+=i*i*y;lc+=i*i*y*y;x[58]+=a1;x[61]+=a2;if(i===f){ta=a1;tb=a2}
  }
  let solo=k<=1,mono=n===k&&k>0,openface=f>0&&m[f-1],delta=(s-4*n)*256
  let rank=wr?8192+c:n*4096+(n===4?s:u.slice(1).reduceRight((a,b)=>4*a+(b&3),0))
  let prior=0
  if(wr){
   x.fill(0,15);x[15]=1024
   prior=score[c]*1024-(c<6?3072*ff:[6144,10240,9216,12288,7680,10240,12800,17920,0][c-6])
   if(c<6){
    let y=u[ff],gain=recip(mask&63&~(1<<c)),hit=y*ff>=r,dead=r>y*ff+5*(ww-ff)
    x[16]=1024;x[17]=ff*256;x[18]=hit?2048:dead?-2048:norm(mar+2*(y-3)*ff,gain)
    x[19]=(y-3)*ff*128;x[20]=(gain+2)>>2;x[21]=hit*1024
    x[45]=x[18]-h;x[46]=(y-3)*1024;x[47]=y>3?(y-3)*ff*256:0
    x[48]=ff*(gain>>4);x[49]=(r>0&&hit)*1024;x[50]=dead*1024;x[51]=(gain===8192)*1024;x[52]=live?x[45]:0;x[53]=(r===0)*1024
   }else x[16+c]=1024
  }else{
   /*HOLD*/
  }
  let raw=bits(mask+32768*r+(wr?2**44+c*2**40+(c<6?u[ff]*2**45:0):first*2**39+u.slice(1).reduceRight((a,b)=>8*a+b,0)*2**21),48)
  let corr=/*CORR*/
  x=x.map(v=>clip((((v+16)>>5)<<21)>>21,-512,511))
  let layer=[]
  for(let j=0;j<23;j++){let v=0;for(let i=0;i<64;i++)v+=W[j*64+i]*x[i];layer.push(activate(v))}
  let value=prior-corr*128
  for(let j=0;j<21;j++){let v=0;for(let i=0;i<23;i++)v+=W[2048+j*64+i]*layer[i];value+=activate(v)*W[3392+j]}
  value=signed(value)
  if(value>best||value===best&&rank<tie){best=value;choice=action;tie=rank}
 }
 return [choice,best]
}
function failures(){return vectors.filter(([z,d,m,u,r,a,b])=>{let got=decide(Array.from({length:5},(_,i)=>d>>(3*i)&7),m,u,r);return got[0]!==a||got[1]!==b})}
