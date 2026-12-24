function evaluate(hand,k,fb){
 const cnt=s=>Array.from({length:6},(_,i)=>s.split(i+1).length-1),d=cnt(hand);
 const pairs=[6,5,4,3,2,1].filter(f=>d[f-1]>=2),sum=[...hand].reduce((a,b)=>a+Number(b),0);
 const score=d.map((n,i)=>n*(i+1)).concat(2*(pairs[0]||0),pairs.length>=2?2*(pairs[0]+pairs[1]):0,3*Math.max(0,...pairs.filter(f=>d[f-1]>=3)),4*Math.max(0,...pairs.filter(f=>d[f-1]>=4)),hand==='54321'?15:0,hand==='65432'?20:0,d.includes(3)&&d.includes(2)?sum:0,sum,d.includes(5)?50:0);
 const options=[];
 if(k){let set=new Set();for(let i=0;i<31;i++)set.add([...hand].filter((_,j)=>i>>j&1).join(''));
 for(let s of [...set].sort((a,b)=>a.length-b.length||Number(a)-Number(b)))options.push([s||'0',-1]);}
 for(let i=0;i<15;i++)options.push(['R'+i,i]);
 const bits=(a,n)=>Array.from({length:n},(_,i)=>a>>i&1);
 const bonus=(w,r)=>r<=0?50:r>5*w?0:Math.min(50,Math.max(0,25+3*(3*w-r)));
 return options.map(([key,row])=>{
 const wr=row>=0,top=wr&&row<6,u=wr?[0,0,0,0,0,0]:cnt(key),c=top?d[row]:0;
 let [h,l]=[...u].sort((a,b)=>b-a),n=u.reduce((a,b)=>a+b,0),f=h?u.lastIndexOf(h)+1:0;
 if(wr){f=top?row+1:0;n=h=c}
 let x=[...bits(32767,15),...bits(63,6),...u.flatMap(a=>bits(a,3)),+(!wr&&k===2),...bits(wr?row:0,4),+wr,...bits(c,3),...bits(f,3),+(h>=2),+(h>=3),+(h>=4),+(l>=2),+(f>0),+(n===h),+(h<=1),+(n>=3),+(h+l===n),1,0,1,+top];
 let v=wr?score[row]-(top?3*f:[6,10,9,12,7.5,10,12.5,17.5,0][row-6]):0;
 if(top)v+=bonus(21-f,63-c*f)-bonus(21,63);
 let history=[new Array(2*genes.length).fill(0)],scores=[1024*v];
 for(let t=1;t<=12;t++){
 const prev=history[t-1],s=x.concat(prev),next=[];let z=1024*v;
 genes.forEach((g,i)=>{for(let j=0;j<2;j++){
 let a=3*j,addr=s[g[a]]+2*s[g[a+1]]+4*s[g[a+2]]+(fb?8*prev[2*i+1-j]:0);
 let bit=g[6+j]>>addr&1;next.push(bit);z+=g[8+j]*bit;
 }});
 history.push(next);scores.push(z);
 }
 return {key,history,scores};
 });
}
function winner(list,t){return list.reduce((a,b)=>b.scores[t]>a.scores[t]?b:a)}
