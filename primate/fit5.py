"""Fit policies using the probability of every complete scorecard."""
import numpy as np
import subprocess, sys, io

def grid(n):
    return np.array([(b/n,c/n) for b in range(n+1) for c in range(n+1-b)])

def evaluate(proc,alt,pts):
    rows=[]
    for j in range(0,len(pts),8):
        batch=pts[j:j+8]
        flat=np.zeros((8,2))
        flat[:len(batch)]=batch
        print(alt,*flat.ravel(),file=proc.stdin,flush=True)
        a=np.loadtxt(io.StringIO(''.join(proc.stdout.readline() for _ in range(8))))
        assert a.shape[0]==8 and np.allclose(a[:,1:3],flat)
        rows.extend(a[:len(batch),3:])
    return np.array(rows)

def search_grid():
    # Prespecified resolution for cross-validation, with denser edges.
    a=np.linspace(0,1,501)
    return np.unique(np.vstack([grid(40),np.c_[a,a*0],np.c_[a*0,a]]),axis=0)

def main():
    pts=search_grid()
    with subprocess.Popen(['./mixture',sys.argv[1]],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True) as proc:
        for alt in (0,1):
            probs=evaluate(proc,alt,pts)
            for step in (.005,.001):
                k=np.log(np.maximum(probs,1e-250)).sum(1).argmax()
                print(alt,pts[k],np.log(probs[k]).sum(),flush=True)

                more=pts[k]+np.array([(b,c) for b in range(-4,5) for c in range(-4,5)])*step
                more=more[(more.min(1)>=0)&(more.sum(1)<=1)]
                pts=np.vstack([pts,more])
                probs=np.vstack([probs,evaluate(proc,alt,more)])
            np.savetxt(sys.argv[2]+str(alt),np.c_[pts,probs])
            pts=search_grid()
        proc.stdin.close()

if __name__=='__main__':
    main()
