from pathlib import Path
import re
for n in ('basebudgetnt','basebudget','unlimitednt'):
 s=Path('d'+n+'/chip.sv').read_text()
 for mode in ('none','first','bonus','few'):
  if n!='basebudgetnt' and mode!='none':continue
  t=s
  for i in [*range(12),*range(38,50)]:
   if mode=='first' and i<12 or mode=='bonus' and i>=38 or mode=='few' and i in [0,3,7,10,38,40,42,44]:continue
   t=re.sub('^'+str(i)+':tweak=.*$','',t,flags=re.M)
  d=Path('d'+n+mode);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(t)
