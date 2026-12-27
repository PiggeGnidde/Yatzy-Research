import sys
from pathlib import Path
from playwright.sync_api import sync_playwright
with sync_playwright() as pw:
 b=pw.chromium.launch(headless=True,executable_path=sys.argv[2] if len(sys.argv)>2 else None)
 p=b.new_page()
 p.on('pageerror',lambda e: print(e))
 p.goto(Path(sys.argv[1]).resolve().as_uri())
 p.wait_for_selector('#roll',timeout=5000)
 assert not p.evaluate('failures()')
 for enabled in (True,False):
  p.evaluate('fresh()')
  p.locator('#end4').set_checked(enabled)
  assert p.evaluate('player([6,3,2,3,6],4360,64,0)[0]')==(44 if enabled else 35)
  p.keyboard.press('a')
  assert p.locator('#end4').is_disabled()
  print(enabled,p.evaluate('''()=>{for(let j=0;j<45&&mask();j++)ai(true);drawHistory();if(mask()||reports().some(r=>r.loss!==r.shadow))throw Error('AI');return reports().length}'''))
