import sys,subprocess
b=int(sys.argv[1])
s=subprocess.check_output([sys.executable,'tight.py',f'12-{b}-12:g64-16pfr'],text=True)
s=s.replace('reg inner;', 'reg inner,review,closegap;').replace('outer<=rolls==0?', 'review<=0;closegap<=0;outer<=rolls==0?')
for i in range(24,12+b):s=s.replace(f'\n{i}:tweak=(',f'\n{i}:tweak=(review&&')
s=s.replace('else outer<=outer+1;',"""else if(outer==30&&rolls==1&&!review&&closegap)begin
 review<=1;outer<=0;best<=0;tiekey<='1;end
 else outer<=outer+1;""")
s=s.replace('if(candidate>best||', '''if(key!=tiekey&&candidate[10:5]>=best[10:5])closegap<=candidate[10:5]==best[10:5];
 if(candidate>best||''')
print(s)
