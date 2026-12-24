from levels import levels
import csv,statistics,os
P=248.4399893778553
A={};B={}
for fn in ['resultA','resultB','resultC']:
 for l in open(fn):
  path,k,m,sd,b,y,t=l.split()
  (A if path.startswith('A') else B)[int(k)]=tuple(map(float,[m,sd,b,y,t]))
ch={int(l[0]):list(map(float,l[1:])) for l in list(csv.reader(open('churn.csv')))[1:]}
z=statistics.NormalDist().inv_cdf(1-.05/56)
if len(B)==20 and len(A)==8:
 with open('results.csv','w') as stream:
  w=csv.writer(stream);w.writerow('ladder K mean loss sd bonus_count yatzy_count above299_count lower_family upper_family'.split())
  for label,d in [('integer',B),('reverse',A)]:
   for k,(m,s,b,y,h) in sorted(d.items()):
    w.writerow([label,k,m,P-m,s,int(b),int(y),int(h),m-z*s/1000,m+z*s/1000])
    print(label,k,round(m,3),round(P-m,3),round(m-z*s/1000,3))
else:
 print('draft');B={k:(244,39,882200,390000,123) for k in range(5,101,5)};A={k:B[k] for k in [5,10,15,20,30,50,60,100]}
from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics as pm
from reportlab.pdfbase.ttfonts import TTFont
for f,n in [('r','Sans'),('b','Sans-Bold'),('s','Serif-Bold')]:pm.registerFont(TTFont(f,'/usr/share/fonts/truetype/dejavu/DejaVu'+n+'.ttf'))
c=Canvas('Yatzy-regeltrappan.pdf',pagesize=(595,842));c.setTitle('Yatzy • Regeltrappan')
G='#104C3B';gold='#FBC95C';ink='#142F2A';pale='#E8F3EC';red='#B2491D';gray='#53625F'
def f(v,n=2):return f'{v:.{n}f}'.replace('.',',')
def box(x,y,w,h,col):
 c.setFillColor(col);c.rect(x,842-y-h,w,h,fill=1,stroke=0)
def t(x,y,z,font='r',size=10,col=ink,right=False):
 c.setFont(font,size);c.setFillColor(col)
 if right:x-=pm.stringWidth(z,font,size)
 c.drawString(x,842-y,z)
 if x+pm.stringWidth(z,font,size)>575 or x<15:print('wide',z)
def line(x,y,x1,y1,color,w=1):
 c.setStrokeColor(color);c.setLineWidth(w);c.line(x,842-y,x1,842-y1)
def dot(x,y,col,r=3):
 c.setFillColor(col);c.circle(x,842-y,r,fill=1,stroke=0)
def head(i,title,sub):
 box(0,0,595,102,G);t(32,23,'APPLIED ABSURD MATHEMATICS     /     YATZY','b',10,gold);t(562,23,str(i)+'   /   7','b',10,gold,True)
 t(31,59,title,'s',24,'#ffffff');t(32,84,sub,'r',10,'#ffffff')
def foot():
 box(32,800,531,1,G);t(32,820,'SVENSK YATZY     /     15 RADER     /     50 BONUSPOÄNG VID 63','b',9,G);c.showPage()
def lines(y,l):
 for i,z in enumerate(l):t(32,y+15*i,z)
head(1,'Lär dig fem regler i taget','Svensk Yatzy  /  Spelguide med heltal  /  Alla tidigare regler gäller när du går upp en nivå.')
t(32,138,'Börja på nivå 10','s',17,G)
lines(163,['Läs de två första blocken på sida 2. Spela några partier innan du lägger till nästa block.',
'De första fem reglerna är ett övningssteg. De sparar alltid en enda valör. Från nivå 10',
'kan du även spela på stegar och två par. På sida 6 ser du vad varje steg gav i snitt.'])
t(32,241,'Två beslut med var sin poängräkning','s',15,G)
lines(264,['Efter slag 1 och 2 jämför du sätt att spara tärningar. Efter slag 3 väljer du en ledig rad.',
'Räkna om från början vid varje beslut. Lägg ihop alla tillämpliga tillägg och avdrag upp',
'till din nivå. Välj högsta jämförelsetalet. Protokollet får alltid de verkliga poängen.'])
for j,(code,txt) in enumerate([('V','En valör. Du sparar alla tärningar av den valören. Pröva synliga valörer.'),
('O','Övriga sätt att spara. Varje alternativ börjar på noll.'),
('S','Sifferraderna ettor till sexor. Pröva bara de lediga raderna.'),
('R','Raderna från ett par till Yatzy. Även nollor får tillägg och avdrag.')]):
 yy=318+j*23;box(32,yy,24,18,G if j<2 else '#82411C');t(40,yy+13,code,'b',10,'#FFFFFF');t(65,yy+13,txt)
t(32,441,'När två alternativ får lika','s',15,G)
lines(464,['Vid omslag vinner det första alternativet i följande ordning. Slå om alla, en valör (högst',
'först), stor stege, liten stege, båda paren, alla 5–6, alla 4–6, alla fem tärningar.',
'För ledig stege sparar du en av varje valör som ingår. Båda paren kräver två par och',
'sparar även femte tärningen vid kåk. Tvåparssumman räknar två av varje valör.',
'Vid radval går du i protokollordning. Ettor till sexor, ett par, två par, tretal, fyrtal,',
'liten stege, stor stege, kåk, Chans, Yatzy. Minst ett par betyder även tre eller fler lika.'])
t(32,582,'Håll koll på bonusen','s',15,G)
lines(605,['Riktmärket är tre av varje valör, alltså 3, 6, 9, 12, 15 och 18. Avvikelsen D är poängen',
'på raden minus riktmärket. Saldot är summan av D på redan ifyllda sifferrader.',
'Exempelvis ger fyra fyror +4. Två femmor ger −5. Tillsammans blir saldot −1.',
'Regler märkta * gäller bara om bonusen fortfarande går att nå och ännu inte är säkrad.',
'Räkna kvarvarande rader före valet. Även en struken rad är tagen.'])
box(32,691,531,84,pale)
t(46,712,'Prova 5, 5, 6, 6, 1 på nivå 10 med tomt protokoll','b',11,G)
for i,l in enumerate(['Sexorna får 8 + 7 + 6 = 21. Femmorna får 8 + 7 + 5 = 20. Båda paren får 22,',
'eftersom kåk är ledig. Spara alltså fyra tärningar. På nivå 5 vann sexorna med',
'15 mot 15 på högsta valör. De fem första reglerna har precis samma värden.']):t(46,731+15*i,l,'r',9.7)
foot()
rules={int(l.split(' ',1)[0]):l.rstrip().split(' ',1)[1] for l in open('svenska')}
assert len(rules)==98
ls=levels()
for page in range(4):
 head(page+2,'Regler '+str(1+25*page)+'–'+str(25+25*page),'V och O gäller omslag. S och R gäller radval. Stjärnan markerar en bonus som ännu står på spel.')
 for j in range(5):
  k=page*25+5*(j+1);y=120+135*j
  box(32,y,531,23,pale);t(41,y+16,'NIVÅ '+str(k),'b',10,G)
  t(550,y+16,'Snitt  '+f(B[k][0])+' p', 'b',10,G,True)
  rr=[rules[i] for i,v in ls[k]]
  if k==5:rr=['V Ge 4, 8, 12, 16 eller 20 för en, två, tre, fyra eller fem lika.',
   'S/R Börja varje ledig rad på vad den ger med tärningarna du har.']+[rules[i] for i in [265,7,54]]
  for n,s in enumerate(rr):
   tag,l=s.split(' ',1);yy=y+42+20*n
   t(55,yy,str(k-4+n),'r',9,gray,True);t(66,yy,tag,'b',9,G if tag in ('V','O') else '#82411C')
   t(95,yy,l,'r',min(10,461/pm.stringWidth(l,'r',1)))
 foot()
head(6,'Vad vinner du på nästa steg?','En miljon testpartier per nivå. Förlust är skillnaden mot det optimala snittet 248,44.')
for j,k in enumerate([0]+sorted(B)):
 y=121+20*j;box(32,y,531,20,G if not k else pale if j%2 else '#F6F8F7')
 row=['Nivå','Heltal','Förlust','Bonus','Nya lås','Nya radval','Baklänges'] if not k else [str(k),f(B[k][0]),f(P-B[k][0]),f(B[k][2]/10000,1)+' %',f(ch[k][0],1)+' %' if k>5 else '–',f(ch[k][1],1)+' %' if k>5 else '–',f(A[k][0]) if k in A else '–']
 for x,v in zip([75,141,212,288,370,454,552],row):t(x,y+14,v,'b' if not k or x==141 else 'r',9.4,ink if k else '#FFFFFF',True)
t(32,569,'Hur ofta ändras besluten?','s',14,G)
lines(590,['Nya lås och nya radval är andelen beslut som ändras från föregående femstegsnivå.',
'Båda modellerna såg exakt samma lägen från 20 000 partier med nivå 15. Omslagen',
'jämförs efter vilka valörer och antal man faktiskt sparar. Sista kolumnen visar snittet för',
'en separat trappa där decimalvikter behölls när vi tog bort regler från nivå 100.'])
t(32,674,'Vad går att säga om fempoängsgränsen?','s',14,G)
safe=[k for k in sorted(B) if B[k][0]-z*B[k][1]/1000>P-5]
lines(695,[('Nivå '+str(safe[0])+' är den första testade heltalsnivå som klarar gränsen med marginal.' if safe else 'Ingen heltalsnivå klarade gränsen med marginal.'),
'Vi använde ungefärliga 95-procentiga intervall med Bonferronikorrigering för 28 test.',
'Osäkerheten gäller slumpen i spelen. Sökningen med åtta linjer kan missa bättre regler.',
'En regel kan innehålla flera villkor. Antalet är ett mått på modellstorlek och säger bara',
'en del om hur lätt reglerna är att lära sig.'])
foot()
head(7,'Sex övningar till kaffet','Vik eller täck över facit. Varje övning börjar med ett tomt protokoll. Använd heltalstrappan.')
t(32,136,'Vad gör du?','s',16,G)
tests=[
('5','Första slaget','5  5  6  6  1','Vilka sparar du?'),
('10','Första slaget','5  5  6  6  1','Ändras ditt beslut?'),
('10','Andra slaget','1  2  3  4  5','Håller du stegen?'),
('15','Första slaget','3  3  3  4  1','Ska fyran med?'),
('15','Andra slaget','6  6  6  5  5','Spara sexorna eller kåken?'),
('15','Sista slaget','1  3  4  5  6','Tar du 19 på Chans?')]
for i,(k,r,d,q) in enumerate(tests):
 yy=154+i*36
 box(32,yy,531,35,pale if i%2==0 else '#F6F8F7')
 t(40,yy+22,str(i+1),'b',10,G);t(64,yy+22,'Nivå '+k,'b',10,G)
 t(130,yy+22,r);t(239,yy+23,d,'b',13,G);t(367,yy+22,q,'r',10)
line(32,394,563,394,gray,.6)
t(32,431,'Facit med jämförelsetal','s',16,G)
for i,(a,b) in enumerate([
('Sexorna.','Båda paren får 8 + 7 var som enskilda valörer. Sexor går före femmor vid lika.'),
('Båda paren.','Tillsammans får de 22 mot 21 för sexorna. Nu behöver du bara kasta om ettan.'),
('Ja.','Liten stege får 20 mot 17 för fyra träffar på stor stege och 16 för femman.'),
('Nej.','Treorna får 12 + 7 + 3 = 22. Att spara en extra sidotärning ingår inte i urvalet.'),
('Behåll alla fem.','Kåken ger 28 åt alternativet alla fem. Sexorna får 12 + 7 + 6 = 25.'),
('Stryk lilla stegen.','Den får 7. Chans får 19 − 13 = 6. Siffrorna drabbas av bonusavdraget.')]):
 yy=462+i*50
 t(33,yy,str(i+1)+'.  '+a,'b',11,G);t(52,yy+17,b)
t(32,778,'Facit följer respektive övningsnivå. Den optimala spelmotorn kan välja andra drag.','r',9,gray)
foot();c.save()
