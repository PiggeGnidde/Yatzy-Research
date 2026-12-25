"""Profile grid likelihood. Input is stdout from lik3 with grid3.txt."""
import sys
import numpy as np


def main():
    grid = np.loadtxt('grid3.txt')
    result = np.loadtxt(sys.stdin)
    assert len(result) == len(grid)
    ll = np.log(result[:, 1:])
    assert np.isfinite(ll).all() and np.allclose(ll.sum(1), result[:, 0])
    p, m, l, y, c, d, t = grid.T
    ordered = (p >= m) & (m >= l)
    const = (p == m) & (m == l)
    models = dict(constant=const, ordered=ordered, free=(p >= 0))
    total = ll.sum(1)
    for name, mask in models.items():
        for rate in sorted(set(d)):
            valid = mask & (d == rate)
            i = np.where(valid, total, -np.inf).argmax()
            print(name, 'D', rate, 'logL', round(total[i], 6), grid[i])
        i = np.where(mask, total, -np.inf).argmax()
        print(name, 'best', grid[i], 'logL', total[i])
        # Scores on held-out cards. Candidate grid stays fixed across splits.
        chosen = np.where(mask[:, None], total[:, None] - ll, -np.inf).argmax(0)
        print('LOO', ll[chosen, np.arange(ll.shape[1])].sum())


if __name__ == '__main__':
    main()
