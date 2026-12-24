import csv,statistics as st,math,sys
def read(name):
    with open('tmp/'+name+'.csv') as f:
        rows=[list(map(int,r)) for r in csv.reader(f)]
    assert len(rows)%2==0 and all(r[:2]==[i//2,i%2] for i,r in enumerate(rows))
    return [(r[-2],r[-1]) if i%2==0 else (r[-1],r[-2]) for i,r in enumerate(rows)]
def describe(name,games):
    score=[(a>b)+.5*(a==b) for a,b in games]
    paired=[(a+b)/2 for a,b in zip(score[::2],score[1::2])]
    print(name,len(games),sum(a>b for a,b in games),sum(a==b for a,b in games),sum(a<b for a,b in games),*[round(x,7) for x in (st.mean(score),st.stdev(paired)/math.sqrt(len(paired)),st.mean(score[::2]),st.mean(score[1::2]),st.mean(a for a,b in games),st.mean(b for a,b in games))],sep=',')
    return paired
print('series,n,wins,ties,losses,share,pairedSE,asStarter,asSecond,mean,opponentMean')
p={s:describe(s,read(s)) for s in sys.argv[1:]}
if 'old' in p and 'new' in p:
    with open('change.csv','w') as f:
        print('series,deltaFirstTeam,pairedSE',file=f)
        for s in ['new','redChange','blueChange','control']:
            d=[x-y for x,y in zip(p[s],p['old'])]
            print(s,st.mean(d),st.stdev(d)/math.sqrt(len(d)),sep=',',file=f)
