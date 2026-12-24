const fs=require('fs')
const elements={}
const window={scrollTo(){}},document={getElementById(id){return elements[id]??={addEventListener(){}}}}
eval(fs.readFileSync('client/engine.js','utf8')+fs.readFileSync('client/race.js','utf8')+fs.readFileSync('client/scores.js','utf8')+fs.readFileSync('client/game.js','utf8').split("const connected=")[0]+String.raw`
V=new Float64Array(fs.readFileSync('values.bin').buffer)
const assert=require('node:assert/strict')
for(const file of ['gap15','ten15']){
 g=fresh();calc()
 for(let row of fs.readFileSync(file,'utf8').trim().split('\n')){
 let [hand,j,p,gj,gp]=row.split(' ')
 for(let r=1;r<=3;r++){
 g.r=r;g.a=[...hand].map(Number);calc()
 if(options[0].j!=null||r===3){
 if(options[0].j!=+j)console.log('diff',row,options[0],options.find(o=>o.j==+j))
 assert.equal(points[id(g.a)-210][gj],+gp);record(+j);break}
 decide(options[0])
 }
 }
 console.log(file,forecast,g.loss)
}
`)
