import sys
import numpy as np
alpha=[0,.025,.05,.075,.1,.125,.15,.175,.2,.225,.25,.275,.3,.318,.35,.4,.45,.5,.6,.75,1]
beta=[0,.25,.5,.75,1]
eps=[0,.0003,.001,.003,.006,.01,.015,.025,.04,.07,.12]
grid=np.array([(a,b,e) for a in alpha for b in (beta if a else [1]) for e in eps])
if __name__=='__main__':
    np.savetxt(sys.stdout,grid,fmt='%.8g')
