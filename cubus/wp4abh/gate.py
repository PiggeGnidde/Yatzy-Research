"""Exact sensitivity to whether a single zero-use veto can cover several situations."""
import numpy as np,csv
from pathlib import Path
out=Path(__file__).resolve().parent
price=np.arange(.005,.305,.01)
buy=np.arange(31)/30
paid=np.r_[0,np.cumsum(price)]/30
with open(out/'gate.csv','w') as f:
 w=csv.writer(f,lineterminator='\n')
 w.writerow(['world','p_alone','p_math','terminal_cost_fraction','bid_shared','bid_veto','gross_break_even_tax','average_cost_of_vetoed_purchases','shared_fresh_buy','productive_fresh_buy_if_gated'])
 for name,q,m,c in [('main',.05,.1,1),('rare',1/20000,0,1),('rare_private',1/20000,0,0),('common_private',.05,.1,0),('rare_plus_math',1/20000,.1,1),('five_pct',.05,0,1)]:
  # share of heir-only events = .05; all other productive events are self-use
  useful=1-q-m
  net=(buy*(useful-.025)/7-useful*paid)/3
  shared=net-(m+c*q)*paid/3
  i,j=shared.argmax(),net.argmax()
  w.writerow([name,q,m,c,i,j,net[j]-shared[i],paid[j]/3,buy[i],buy[j]])
