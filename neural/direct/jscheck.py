s=open('Yatzy-Direkt.html').read().split('<script>')[1].split('</script>')[0]
open('jscheck.js','w').write('''const elements={dice:{value:'65331'},turn:{value:'2'},pts:{value:'0',checkValidity:()=>true},rows:{},choice:{},alternatives:{}},document={getElementById:k=>elements[k],querySelectorAll:s=>Array.from({length:15},()=>({checked:true})),addEventListener:()=>{}};\n'''+s+'''
if(pos!==bytes.length||holds.length!==210)throw Error('size')
for(let j=2;j>=0;j--){elements.turn.value=j;update();console.log(j,elements.choice.textContent,elements.alternatives.innerHTML)}
for(let i=0;i<7776;i++){let d=i.toString(6).padStart(5,'0').split('').map(v=>1+Number(v)).join('');elements.dice.value=d;elements.turn.value=i%3;update();if(!elements.choice.textContent)throw Error(d)}
''')
