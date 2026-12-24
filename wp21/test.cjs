const e={},document={getElementById(id){return e[id]??={}}}
eval(require('fs').readFileSync('Bluff-Yatzy.html','utf8').split('<script>')[1].split('</script>')[0]+`
if(Math.abs(value(pstar)-maximum)>1e-12||lines.length!==74)throw Error()
for(let i=0;i<=10000;i++){let p=i/10000;if(value(p)>maximum+1e-12||((p<pstar)!=(select(p)[3]==='11156')))throw Error(i)}
for(let p of [0,.5,pstar,1]){show(p);console.log(e.v.textContent,e.move.textContent)}
`)
