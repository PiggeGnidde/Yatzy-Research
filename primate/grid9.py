"""Columns are the cost on turns 1 through 15. Gamma zero is constant."""
import numpy as np
x=np.arange(14,-1,-1)/14
def curves():
    yield 'zero',0,0,np.zeros(15)
    for c in [0.5,1,1.5,2,2.5,3,4,5,6,8,10,12,16,24,32]:
        for g in [0,.25,.5,1,2,4]:
            yield 'decay' if g else 'constant',c,g,c*x**g
    for c in [0.5,1,1.5,2,2.5,3,4,5,6,8,10,12,16,24,32]:
        for g in [.25,.5,1,2,4]:
            yield 'reverse',c,g,c*x[::-1]**g
    for c in [0.5,1,1.5,2,2.5,3,4,5,6,8,10,12,16,24,32]:
        for g in [3,6,8]:
            yield 'decay',c,g,c*x**g
            yield 'reverse',c,g,c*x[::-1]**g
if __name__=='__main__':np.savetxt(__import__('sys').stdout,[x[-1] for x in curves()])
