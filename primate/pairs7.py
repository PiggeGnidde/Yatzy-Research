"""Exploratory co-occurrence of Yatzy among seats on the same sheet."""
import sys
import numpy as np


def pairs(cards, player, sheet, repeats=100000):
    # Condition on who played on each sheet and each player's number of hits.
    hit = (cards[:, 14] == 50).astype(int)
    _, group = np.unique(sheet, return_inverse=True)
    seats = [np.where(player == p)[0] for p in np.unique(player)]
    if not all(len(np.unique(group[idx])) == len(idx) for idx in seats):
        raise ValueError("Provide unique player IDs within each sheet")
    totals = np.bincount(group, weights=hit)
    observed = int((totals*(totals-1)/2).sum())
    rng = np.random.default_rng(20261226)
    vals = []
    for start in range(0, repeats, 1000):
        n = min(repeats-start, 1000)
        counts = np.zeros((n,len(totals)),np.int16)
        for idx in seats:
            counts[:, group[idx]] += rng.permuted(np.broadcast_to(hit[idx],(n,len(idx))),axis=1).astype(np.int16)
        vals.extend((counts*(counts-1)//2).sum(1))
    vals = np.array(vals)
    print("sheets",len(totals),"pairs",observed,"null mean",vals.mean(),
          "null 2.5/97.5%",np.percentile(vals,[2.5,97.5]),
          "upper tail",(1+(vals>=observed).sum())/(1+repeats))


if __name__ == '__main__':
    data=np.loadtxt(sys.argv[1],int)
    m,s=np.loadtxt(sys.argv[2],int).T
    pairs(data[m>0],m[m>0],s[m>0])
