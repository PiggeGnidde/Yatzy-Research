"""WP2c/d. Run from this directory after extracting ../wp1/events."""
from pathlib import Path
import numpy as np
from scipy.optimize import minimize
from scipy.signal import fftconvolve
from scipy.special import ndtr


def observe():
    # Simulator only. Same pauses as in WP1.
    _, t, m = np.fromfile(Path('../wp1/events'), np.uint8).reshape(-1, 3).T
    start = np.r_[0, np.flatnonzero((m > 0) | (t > 0)) + 1]
    z = np.random.default_rng(42).lognormal(-.5 * .45**2, .45, len(t))
    def clock(dt):
        return np.minimum(63, np.rint(4 * np.add.reduceat(dt, start[:-1]))).astype(int)
    return clock(np.full(len(t), 2.)), clock(z * np.choose(t, [2, 5, 20]))


def recurrence(y):
    # No pause parameters. Count repeated saturation events, lags 1..80.
    idx = np.flatnonzero(y == 63)
    v = (y == 63)
    N = len(v)
    return np.array([v[idx[idx < N-j]+j].sum() / (N-j) / v.mean()**2
                     for j in range(1, 81)])


def templates(mu, n=7):
    # Discretize lognormals at midpoint grid. Only mass below 16 seconds needed.
    grid = 4096
    edges = np.arange(1, 16 * grid + 1) / grid
    def density(mean):
        return np.diff(np.r_[0, ndtr((np.log(edges/mean)+.45**2/2)/.45)])
    a = density(mu)
    out = []
    for c in [a, density(5), density(20)]:
        for i in range(n):
            # Sum of i+1 midpoint variables. Split exact quantizer boundary ties.
            C = np.r_[0, np.cumsum(c)]
            cuts = grid*(np.arange(63)+.5)/4 - i/2
            cdf = np.interp(cuts, np.arange(len(C)), C)
            out.append(np.maximum(0, np.diff(np.r_[0, cdf, 1])))
            c = fftconvolve(c, a)[:len(a)]
    return np.array(out).T.reshape(64, 3, n)


def fit(y, D, k):
    # A gap may end with another throw, or the next round/game.
    A = np.column_stack((D[:, 0, :k-1], D[:, 1, :k], D[:, 2, :k]))
    h = np.bincount(y, minlength=64)/len(y)
    def objective(w):
        p = A @ w + 1e-20
        return -h @ np.log(p) + sum(w)-1, 1-A.T @ (h/p)
    size = A.shape[1]
    sol = minimize(objective, np.full(size, 1/size), jac=True, method='L-BFGS-B',
                   bounds=[(0,None)]*size, options={'ftol':1e-15, 'gtol':1e-10,
                   'maxiter':5000, 'maxls':100})
    assert sol.success, sol.message
    w = sol.x / sol.x.sum()
    dev = 2*len(y)*np.sum(h*np.log((h+1e-20)/(A@w+1e-20)))
    return (dev+(size-1)*np.log(len(y)), (w[-2*k:].sum()/w[-k:].sum()
            if w[-k:].sum() else np.inf), dev)


def main():
    equal, y = observe()
    print('Equal clock: tick histogram', dict(zip(*[r.tolist() for r in np.unique(equal,return_counts=True)])))
    print('Equal clock: largest multiple of GCD', equal.max()//np.gcd.reduce(equal))
    a,b = np.array_split(y,2)
    rng = np.random.default_rng(127)
    g = recurrence(a)
    lag = g.argmax()+1
    print('Discovery peak lag',lag,'lift',round(g.max(),4))
    shuffled = rng.permutation(b)
    print('Confirmation lag / real lift / shuffled lift')
    R,S = recurrence(b), recurrence(shuffled)
    for j in [lag,2*lag]:
        print(j,round(R[j-1],4),round(S[j-1],4))
    print('Confirmation peak lag', R.argmax()+1)
    print('Shuffled maximum over 80 lags',round(S.max(),4))
    for mu in [2,1.9,2.1]:
        D = templates(mu)
        print('Assumed short mean',mu)
        for label, obs in [('first',a),('second',b),('pooled',y)] if mu==2 else [('pooled',y)]:
            f = np.array([fit(obs,D,k) for k in range(1,8)])
            j = f[:,0].argmin()
            print(label, 'winning K',j+1,'rounds per game',round(f[j,1],3),
                  'deviance',round(f[j,2],2))
            print('Delta penalized score for K=1..7', np.round(f[:,0]-f[j,0],2).tolist())
            if label=='pooled' and mu==2:
                print('K forced to 5: rounds per game',round(f[4,1],3))

if __name__ == '__main__':
    main()
