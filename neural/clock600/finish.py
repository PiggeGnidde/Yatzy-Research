from pathlib import Path
for ix in range(12):
 name=['am015fff','cm015fff'][ix%2]
 s=Path('d'+name+'/chip.sv').read_text()
 if ix//2%2==0:s=s.replace('&&!(i==85&&j==43)','')
 if ix<8:s=s.replace('credit<=credit-1','credit<=credit>>1')
 if ix>=4:
  s=s.replace("if(candidate>best||best==0)","if(best==0||candidate>best)")
  s=s.replace("sc=(u[1]==5||u[2]==5||u[3]==5||u[4]==5||u[5]==5||u[6]==5)?50:0;","sc=(&{hand[2:0]==hand[5:3],hand[2:0]==hand[8:6],hand[2:0]==hand[11:9],hand[2:0]==hand[14:12]})?50:0;")
 if ix%4>=2:
  s=s.replace('rolls==1&&!wr','!wr&&rolls==1').replace('candidate>best','best<candidate')
  s=s.replace('if(j==43)','if(j==44)').replace('if(j==42)','if(j==45)')
 d=Path('df'+str(ix));d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
