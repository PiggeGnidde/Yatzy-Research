from statistics import mean,stdev
def read(team):
    a=list(map(int,open(team+'/scores.txt')))
    assert len(a)==100000
    print(team, 'mean', mean(a),'SE',stdev(a)/len(a)**0.5,'min',min(a),'max',max(a))
    return a
r,b=map(read,['red','blue'])
def compare(title,pairs):
    d=[x-y for x,y in pairs]
    print(title,'red, ties, blue',sum(x>0 for x in d),d.count(0),sum(x<0 for x in d))
compare('same rolls',zip(r,b))
compare('independent rolls',zip(r[::2],b[1::2]))
compare('reverse draw',zip(r[1::2],b[::2]))
