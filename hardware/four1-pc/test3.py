from playwright.sync_api import sync_playwright
from pathlib import Path
with sync_playwright() as pw:
 b=pw.chromium.launch(headless=True)
 p=b.new_page(viewport={'width':1280,'height':720});p.on('pageerror',lambda e:print(e));p.goto(Path('Four1-v3.html').resolve().as_uri())
 p.wait_for_selector('#roll',timeout=4000)
 print(p.evaluate('policy(32767,63).start'),p.evaluate('failures()'))
 p.evaluate("window.i=0;window.seq=[2,3,3,6,1,1,1,1,2,3,2];Math.random=()=> (window.seq[window.i++]-.5)/6;board=[3,6,9,12,15,18,12,18,null,0,0,0,23,23,50];render()")
 for k in ['Space','2','3','Space','Space']:p.keyboard.press(k)
 for _ in range(2):p.locator('#rows button').nth(8).click()
 print(p.locator('#casts').inner_text(),p.locator('#summary').inner_text(),p.evaluate("document.body.scrollHeight"))
 p.screenshot(path='example.png',full_page=True)
 assert p.locator('#total').inner_text()=='248 p'
 assert p.evaluate("Math.abs(reports()[0].loss-1.0638342335390947)<1e-10 && reports()[1].loss===0 && reports()[2].loss===0")
 p.locator('#open').click()
 assert 'Omgång 15' in p.locator('#review').inner_text()
 p.reload();p.wait_for_selector('#roll')
 print(p.evaluate('''()=>{let runs=[];for(let i=0;i<6;i++){fresh();for(let j=0;j<45&&mask();j++)ai(true);if(mask()||reports().some(r=>r.loss!==r.shadow))throw Error('AI');runs.push(reports().length)}
 fresh();roll();ai(false);if(reports().length)throw Error('leak');roll();if(!reports()[0].hint)throw Error('hint');roll();record(0);if(reports().length!==3)throw Error('count');roll();if(reports().length!==3)throw Error('dup');fresh();if(reports().length)throw Error('reset');return runs}'''))
