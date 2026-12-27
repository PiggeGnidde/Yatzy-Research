from playwright.sync_api import sync_playwright
from pathlib import Path
import sys
with sync_playwright() as pw:
 b=pw.chromium.launch(headless=True,executable_path=sys.argv[2] if len(sys.argv)>2 else None)
 p=b.new_page(viewport={'width':1280,'height':720})
 p.on('pageerror',lambda e: print(e))
 p.goto(Path(sys.argv[1]).resolve().as_uri())
 p.wait_for_selector('#roll',timeout=5000)
 assert not p.evaluate('failures()')
 vs=[list(map(int,l.split())) for l in Path('vectors.txt').read_text().splitlines()]
 errors=p.evaluate('''vs=>vs.filter(([raw,m,u,k,mode,a,v])=>{let [x,y]=player(Array.from({length:5},(_,i)=>raw>>(3*i)&7),m,u,k,mode);return x!==a||(v&&v!==y)})''',vs)
 print('vectors',len(vs),'errors',len(errors),errors[:2]);assert not errors
 for mode in [0,1,2,3,4,5,6,7,12,13,14,15]:
  p.evaluate('fresh()')
  for i,t in enumerate(['end4','hold','res','mid']):
   if i==3 and not mode&4:continue
   p.locator('#'+t).set_checked(bool(mode>>i&1))
  p.keyboard.press('a')
  assert p.locator('#end4').is_disabled()
  print(mode,p.evaluate('''()=>{for(let j=0;j<45&&mask();j++)ai(true);drawHistory();if(mask()||reports().some(r=>r.loss!==r.shadow))throw Error('AI');return reports().length}'''))
