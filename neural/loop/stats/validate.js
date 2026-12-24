const fs=require('fs');const genes=fs.readFileSync('r128.loop','utf8').trim().split('\n').map(l=>l.trim().split(/ +/).map(Number));
eval(fs.readFileSync('engine.js','utf8'));
let n=0;
for(let line of fs.readFileSync('hands','utf8').trim().split('\n')){
 let [hand,k,oracle,...ref]=line.split(' ');
 for(let fb=0;fb<=1;fb++){
 let opts=evaluate(hand,+k,fb);
 for(let t=1;t<=12;t++){let w=winner(opts,t),value=w.key+':'+w.scores[t];if(value!==ref[12*fb+t-1])throw Error([hand,k,fb,t,value,ref[12*fb+t-1]]);n++}
 }
}
console.log(n,'decisions and scores matched')
