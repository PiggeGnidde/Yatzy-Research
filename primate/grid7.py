"""Common likelihood grid for all utility levels. Last columns are padded by lapse."""
import sys
import numpy as np
alpha=[0,.05,.1,.15,.2,.25,.3,.35,.4,.45,.5,.6,.75,1.]
beta=[0,1/3,2/3,1.]
eps=[0,.001,.003,.006,.01,.015,.02,.03,.045,.065,.10]
grid=np.array([(a,b,e) for a in alpha for b in (beta if a else [1]) for e in eps])
if __name__=='__main__':
    np.savetxt(sys.stdout,grid,fmt='%.16g')
