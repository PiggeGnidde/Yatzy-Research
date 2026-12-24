# Remove only Red's two observed flags. Estimate unconditional remaining
# mean and SD by turn from the opponent in public training scores.
import csv,statistics as st,pathlib
x={13:[],14:[],15:[]}
for row in csv.reader(open('tmp/train.csv')):
    _,starter,*s=map(int,row)
    blue=s[1-starter::2]
    for k in x:x[k].append(blue[-1]-blue[k-1])
q=[(round(st.mean(a)),round(st.pstdev(a))) for a in x.values()]
print(q)
s=pathlib.Path('red/v1.cpp').read_text()
a='auto q=pred[t-10][2*bonus+yat];'
assert a in s
s=s.replace(a,'static const int unconditional[3][2]={'+','.join('{%d,%d}'%z for z in q)+'}; auto q=unconditional[t-13];')
pathlib.Path('red/control.cpp').write_text(s)
