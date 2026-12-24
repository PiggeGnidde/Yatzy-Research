const e={},document={getElementById(id){return e[id]??={selectedIndex:0}}};
eval(require('fs').readFileSync('Yatzy-WP18.html','utf8').split('<script>')[1].split('</script>')[0]+
'for(let k=1;k<=15;k++)for(let m=0;m<3;m++)for(let p=0;p<4;p++){e.mode.selectedIndex=m;e.pick.selectedIndex=p;draw(k);if(/NaN|undefined/.test(JSON.stringify(e))||e.order.innerHTML.split("</span>").length!=16)throw Error(k)}')
