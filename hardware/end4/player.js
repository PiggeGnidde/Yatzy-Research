function player(d,m,u,left,on=$('end4').checked){
 const base=decide(d,m,u,left)
 if(left||!on)return base
 let k=0,addr=0,possible=u,rows=[]
 for(let i=0;i<15;i++)if(m>>i&1){
  rows.push(i);if(++k>4)return base
  if(i<6)possible+=5*(1+i)
  let c=1;for(let j=1;j<=k;j++)c=c*(i-j+1)/j
  addr+=c
 }
 if(!k||(u<63&&possible>=63))return base
 const word=endROM[addr+[0,0,15,120,575][k]],s=scores(d)
 let best=-1,a
 rows.forEach((i,j)=>{let v=4*s[i]+((word>>>(8*j))&255);if(v>best){best=v;a=32+i}})
 return [a,base[1]]
}
