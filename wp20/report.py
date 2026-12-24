from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics as pm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor
from reportlab.lib.utils import simpleSplit
import glob,csv
for f,t in [('R','lato/*400Regular'),('B','lato/*700Bold'),('T','cormorant-garamond/*700Bold')]:pm.registerFont(TTFont(f,glob.glob('/usr/share/fonts/truetype/artifacts/'+t+'.ttf')[0]))
W,H=595,842
c=Canvas('WP20-Avkodning.pdf',pagesize=(W,H))
title='Allt du inte visste om Yatzy och aldrig trodde du skulle få reda på'
c.setTitle("WP20 • Avkoda Bellman")
g='#104537';ink='#193932';mut='#49665c';red='#994428';paper='#fbfaf5';gold='#ffcd68';white='#ffffff';pno=0
def box(x,y,w,h,col):
 c.setFillColor(HexColor(col));c.rect(x,H-y-h,w,h,fill=1,stroke=0)
def tx(x,y,s,f='R',z=11,col=ink,right=False):
 c.setFillColor(HexColor(col));c.setFont(f,z)
 assert pm.stringWidth(s,f,z)<=(x if right else W-x)-12,(s,z)
 (c.drawRightString if right else c.drawString)(x,H-y,s)
def page(tag,name):
 global y,pno
 if pno:close()
 pno+=1;box(0,0,W,H,paper);tx(43,42,'YATZYKATEKESEN     /     '+tag,'B',10,red);tx(552,42,'24 DEC 2026     •     1.0','B',10,mut,True)
 tx(43,93,name,'T',32,g);y=125
def close():
 print(pno,y);assert y<803
 box(43,793,509,1,'#c6d3c9');tx(43,813,'APPLIED ABSURD MATHEMATICS','B',9,mut);tx(552,813,str(pno).zfill(2),'B',10,g,True);c.showPage()
def para(s,b=False):
 global y
 f='B' if b else 'R'
 for l in simpleSplit(s,f,12,505):tx(43,y,l,f,12,g if b else ink);y+=16
 y+=7
def sub(s):
 global y
 tx(43,y+9,s,'T',22,red);y+=33
def eq(s):
 global y
 box(43,y-10,509,36,'#e1ede5');tx(54,y+13,s,'B',12,g);y+=45
def table(rows,h=23):
 global y
 n=len(rows[0]);ww=[max(pm.stringWidth(str(r[j]),'B',10.5) for r in rows)+13 for j in range(n)]
 assert sum(ww)<509,ww
 gap=(509-sum(ww))/(n-1)
 y-=5
 for i,r in enumerate(rows):
  box(43,y,509,h,g if i==0 else ('#eaf0e9' if i%2 else '#f4f4ed'))
  x=43
  for j,s in enumerate(r):
   w=ww[j]+(gap if j else 0)
   tx(x+w-7 if j else x+7,y+h/2+3.5,str(s),'B' if i==0 or not j else 'R',10.5,white if i==0 else ink,j>0);x+=w
  y+=h
 y+=21
def fmt(x):return ('%.2f'%float(x)).replace('.',',')
import numpy as np
x=np.loadtxt('means.txt');q=np.loadtxt('base.txt')[1:]
page('WP20    /    1','Kan man avkoda en Yatzyspelare?')
para('Du ser totalsumman efter varje tur. Motståndaren spelar för högsta förväntade poäng. Vi känner spelreglerna och hur likvärdiga beslut avgörs. Tärningarna, valen och protokollet är dolda. Bonusen ingår direkt i det kast där överdelen når 63.',True)
para('Vi jämför två observatörer. Den ena får omgångsnummer och totalpoäng just nu. Den andra minns alla totaler. Tabellen anger sannolikheten i procent för att den bästa gissningen är helt rätt. Rader betyder mängden fyllda rader. Protokoll kräver också rätt poäng på varje rad.')
f=lambda a:('%.1f'%(a*100)).replace('.',',')
table([['Tur','Rader, bara summa','Rader, historik','Protokoll, historik','Övre summa*, historik']]+[[i+1,f(q[i,1]),f(x[i,8]),f(x[i,10]),f(x[i,11])] for i in range(15)],20)
para('* Övre summa kapad vid 63. Efter sista turen vet vi alltid vilka rader som är fyllda. Deras poäng är entydiga i 16,7 % av serierna. Väljer vi det mest sannolika förslaget träffar vi rätt i 66,3 %.')
sub('Efter åtta turer')
para('Bland 6 435 tänkbara uppsättningar återstår i snitt 43,1 med positiv sannolikhet. Genomsnittlig entropi är 3,28 bitar. Det motsvarar ett geometriskt medel på 9,7 lika sannolika alternativ. Bara summan ger 1,62 % rätt, historiken 31,8 %.')
page('WP20    /    2','Poängserien som kod')
para('Skriv totalerna 18, 36, 46, 64. Ökningarna är 18, 18, 10, 18. Den mest sannolika förklaringen ger 18 på sexor, 10 på par, 18 på två par och 18 på tretal. Sannolikheten är 84,3 %. Ordningen mellan de tre artonpoängarna behöver inte gå att avgöra.',True)
sub('Framåträkning')
para('Ett dolt protokoll x får vikten w. Från dess öppna rader och övre delsumma beräknas Bellmans val efter varje kast. Sannolikheten förs fram över alla kast och optimala omslag till en fördelning över rad och poäng. Endast övergångar som ger den observerade ökningen behålls.')
eq('Ny vikt för y = summan av w(x) × P(y, observerad ökning | x), normaliserad')
para('Vägar till samma protokoll läggs ihop. För att gissa lediga rader summerar vi en gång till över protokoll med samma öppna rader. Det mest sannolika protokollet behöver därför inte ha den mest sannolika mängden lediga rader.')
sub('Vilken kompletterande upplysning hjälper mest?')
para('Målet här är att skatta motståndarens förväntade slutpoäng, givet historiken. Vi mäter hur stor del av variansen i den dolda Bellmanprognosen som försvinner om vi får ett extra besked. Framtida tärningstur ingår inte. Kolumnerna överlappar.')
table([['Tur','Övre summa*','Hela övre läget','Chans ledig?','Yatzy ledig?']]+[[i+1]+[f(x[i,j]/x[i,17])+' %' for j in [20,18,34,35]] for i in (4,7,9,11,13)])
para('Hela övre läget betyder öppna sifferrader och övre summa kapad vid 63. Den starkaste enskilda ja/nej-frågan bland de 15 radfrågorna är Chans vid varje tur 1–14 i urvalet. En femtiopoängsökning avslöjar redan Yatzy. Chans kan dölja sig bland många andra utfall.')
para('Resultaten för historik bygger på 50 000 simulerade serier med exakt framåträkning för varje serie. Standardfelet för träffmåtten rader och protokoll är högst 0,12 procentenheter. Jämförelsen med bara summan använder full sannolikhetsräkning.')
page('WP20    /    3','När är informationen värd något?')
para('Fem rader kvar i underdelen. A börjar, B spelar för seger och känner A:s strategi. Båda har samma öppna rader vid starten. Vi väger alla 126 kombinationer lika och prövar 121 poängskillnader. En oavgjord match ger en halv matchpoäng.',True)
para('Tabellen visar A:s tapp i procentenheter mot att spela för matchen från fem rader kvar. A spelar först för egen poäng och växlar sedan med k rader kvar. Positiv differens betyder att A leder.')
v=np.loadtxt('margin.csv',delimiter=',')
table([['Differens','Aldrig byte','k = 1','k = 2','k = 3','k = 4']]+[[i]+[fmt(a) for a in v[i+60,7:12]] for i in [-60,-30,-24,-10,0,1,10,30,60]],19)
sub('Ett separat test med dold sista rad')
para('B spelar vanlig poäng-Bellman även på sista turen. Vi drar B:s historik från vanliga partier efter 14 turer. A har Chans kvar och spelar först. Vi sätter poängskillnaden separat som ett handikapp. A optimerar alla tre kast för matchen. Siffrorna är förväntad matchpoäng i procent.')
table([['Differens','Bara differens','Även B:s summa','Historik','Protokoll']]+[[int(y[0])]+[fmt(a*100) for a in y[1:5]] for y in np.loadtxt('vals')],20)
para('Vi skattar tappet mot full information på samma 50 000 serier och drar av det från det exakt beräknade fullinformationsvärdet. Standardfelet är under 0,001 procentenheter. Testet avser en känd motståndare, inte en jämvikt med bluff.')
para('För att testa bluff behöver vi låta båda välja strategiskt. En tvetydig ökning räcker inte som bevis. Att dölja information måste förbättra matchvärdet även när motståndaren känner till hur bluffen används.')
close();c.save()
