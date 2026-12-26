from tune import *
# same weights and decision examples, unrestricted update on all lanes
if __name__=='__main__':
 p=[(65535,0,1)]*3
 print(mp.Pool(3).map(fit,[('regular',p+[(0,0,1)],12000,.8),('uniform',p+p[:1],12000,.8),('flat',p+[(10240,0,1)],12000,.8)]))
