from sort import *
import csv
d={k:(k,m,a) for k,m,a in read()}
with open("resultat.csv","w",encoding='utf-8-sig') as f:
 w=csv.writer(f,delimiter=';')
 w.writerow('Bonus Gräns Yatzyvärde Liten Stor Max_procent SD_pp Stryk_per_parti RMS_procent Medelpoäng Bonusprocent Ettor Tvåor Treor Fyror Femmor Sexor Par Tvåpar Tretal Fyrtal Liten_stege Stor_stege Kåk Chans Yatzy'.split())
 for k,m,a in sorted(d.values(),key=lambda x:x[1][0]):
  if not k[0]:m[-1]=''
  w.writerow([str(v).replace('.',',') for v in [*k,*m,*a]])
print(len(d))
for k,r in d.items():
 if k[:2]==(50,63):show(r)
