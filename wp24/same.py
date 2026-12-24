import csv,statistics as st
from collections import defaultdict
# Within-score comparison. Use overlap weights proportional to n0*n1/(n0+n1).
print("team,turn,matchedScores,withoutBonus,withBonus,difference")
for team in (0,1):
 for k in (11,13,14):
    hist=defaultdict(lambda:[[],[]])
    for row in csv.reader(open('tmp/train.csv')):
        _,seat,*tot=map(int,row)
        a=tot[team^seat::2]
        bonus=any(y-x>50 for x,y in zip([0]+a,a[:k]))
        hist[a[k-1]][bonus].append(a[-1]-a[k-1])
    v=[(len(x)*len(y)/(len(x)+len(y)),st.mean(x),st.mean(y)) for x,y in hist.values() if x and y]
    m,n=[sum(z[0]*z[i] for z in v)/sum(z[0] for z in v) for i in [1,2]]
    print(team,k,len(v),m,n,m-n,sep=',')
