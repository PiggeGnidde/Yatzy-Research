const fs=require('fs');const dom={};const document={getElementById(k){return dom[k]??={style:{}}},querySelectorAll:()=>[],addEventListener(){}}
document.getElementById("scope").value="exact";document.getElementById("axis").value="bytes";document.getElementById("gen").value="6"
eval(fs.readFileSync('Yatzy-Pareto.html','utf8').split('<script>')[1].split('</script>')[0])
console.log(dom.heading.innerHTML||dom.heading.textContent,dom.detail.textContent);
fs.writeFileSync('/tmp/fig.svg','<svg xmlns="http://www.w3.org/2000/svg" width="940" height="415"><rect width="100%" height="100%" fill="white"/><style>text{font-family:DejaVu Sans;fill:#3a5363;font-size:14px}</style>'+dom.plot.innerHTML+'</svg>')
for(let s of ['all','small','gen','near','exact'])for(let a of ['mac','bytes'])for(let k of [true,false]){
 dom.scope.value=s;dom.axis.value=a;dom.front.checked=k;draw();
 if(/NaN|undefined/.test(dom.plot.innerHTML+dom.rows.innerHTML)||!dom.rows.innerHTML)throw Error('chart')
}
