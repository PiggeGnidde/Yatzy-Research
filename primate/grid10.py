"""All zero-cost cases collapse to one row."""
import numpy as np,sys
x=np.arange(14,-1,-1)/14
def curves():
    yield 0,0,np.zeros(15)
    for c in [1,1.5,2,2.5,3,4,5,8,16,24]:
        for g in [0,.25,1,4]:
            yield c,g,c*x**g
if __name__=='__main__':np.savetxt(sys.stdout,[v for c,g,v in curves()])
