const fs=require('fs'),read=f=>fs.readFileSync(f,'utf8'),dir=process.argv[2]+'/'
const endROM=read('offset.hex').trim().split(/\s+/).map(x=>parseInt(x,16))
const raw=fs.readFileSync(process.argv[3])
function bench(){
 V=new Float64Array(raw.buffer,raw.byteOffset,raw.length/8)
 let seed=4123456
 function die(){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return 1+Math.floor((seed>>>0)*6/4294967296)}
 function game(tape,on){
  let m=32767,u=0,l=0
  for(let i=0;i<15;i++){
   let d=[],a=0
   for(let j=0;j<3;j++){
    d=tape[i*3+j].map((x,b)=>a>>b&1?d[b]:x)
    a=player(d,m,u,2-j,on)[0];l+=oracle(d,m,u,2-j).loss(a)
    if(a>=32){let r=a-32;if(r<6)u+=scores(d)[r];m^=1<<r;break}
   }
  }
  if(m)throw Error('unfinished')
  return l
 }
 let x=0,y=0,z=0,c=0
 for(let i=1;i<=+process.argv[4];i++){
  let t=Array.from({length:45},()=>Array.from({length:5},die))
  let a=game(t,false),b=game(t,true)
  x+=a;y+=b;z+=(a-b)**2;c+=Math.abs(a-b)>1e-8
  if(i%500===0)console.log(i,x/i,y/i,(x-y)/i,Math.sqrt((z-(x-y)**2/i)/(i*(i-1))),c)
 }
}
eval([read(dir+'engine.out.js'),read(dir+'judge.js'),read('player.js'),'('+bench.toString()+')()'].join('\n;\n'))
