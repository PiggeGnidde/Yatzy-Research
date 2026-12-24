import csv,statistics
from collections import defaultdict
s=defaultdict(list)
for row in csv.reader(open('tmp/train.csv')):
    _,seat,*tot=map(int,row)
    for team in (0,1):
        a=tot[team^seat::2]
        for k in (11,13,14):
            bonus=any(y-x>50 for x,y in zip([0]+a,a[:k]))
            s[team,k,bonus].append(a[-1]-a[k-1])
print('team,played,bonus,n,meanRemaining,sd,zeroFraction')
for key,v in sorted(s.items()):
    print(*key,len(v),statistics.mean(v),statistics.stdev(v),v.count(0)/len(v),sep=',')
