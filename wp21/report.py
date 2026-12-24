from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics as pm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor
from reportlab.lib.utils import simpleSplit
import glob,csv
for f,t in [('R','lato/*400Regular'),('B','lato/*700Bold'),('T','cormorant-garamond/*700Bold')]:pm.registerFont(TTFont(f,glob.glob('/usr/share/fonts/truetype/artifacts/'+t+'.ttf')[0]))
W,H=595,842
c=Canvas('WP21-Bluff-Yatzy.pdf',pagesize=(W,H))
title='Allt du inte visste om Yatzy och aldrig trodde du skulle få reda på'
c.setTitle("WP21 • Bluff-Yatzy")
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
page('WP21    /    BLUFF-YATZY','Den sjätte tärningen')
para('Kan en perfekt spelare behöva slumpa sitt radval? Ja. Nedan finns ett slutspel där varje fast val kan exploateras, även med optimala kast i fortsättningen.',True)
para('A leder med två poäng. A har par och kåk kvar. B har bara tretal. A har slagit färdigt och visar 1 2 3 4 6. Båda valen ger noll. B ser poängökningen men inte raden. B spelar sedan sin sista tur och A avslutar. Båda känner till utgångsläget och spelreglerna.')
para('I detta första försök är den aktuella handen känd och det finns ingen tidigare hemlig slump att använda. De båda sista turerna startar med fem nya tärningar och har högst tre kast vardera. En vinst ger 1, oavgjort ½ och förlust 0.')
sub('Vad kan A garantera mot bästa svar?')
table([['A:s regel','Sannolikhet att ha par kvar','A:s matchvärde'],['Stryk alltid par','0 %','50,5158 %'],['Stryk alltid kåk','100 %','48,2555 %'],['Singla slant','50 %','53,7122 %'],['Jämviktsblandning','41,1596 %','53,9980 %']],26)
para('Alltså 3,4822 procentenheter bättre än det bästa fasta valet. B får veta precis hur A slumpar men får inte se utfallet. Med öppen rad hade A valt att behålla kåken som sista möjlighet.')
sub('Sedan får B tre ettor')
for i,n in enumerate([1,1,1,5,6]):
 x=45+57*i;box(x,y-5,46,46,gold if i<3 else '#deede1')
 for j in {1:[4],5:[0,2,4,6,8],6:[0,2,3,5,6,8]}[n]:
  c.setFillColor(HexColor(g));c.circle(x+11+12*(j%3),H-y-6-12*(j//3),3.7,fill=1,stroke=0)
y+=66
para('B:s första slag är 1 1 1 5 6. Om A har par kvar kan 15 på tretal garantera segern, eftersom A högst når 12 plus sin ledning på två. Har A kåk kvar räcker det ofta att ta tre poäng och hoppas på en miss.')
eq('Vid jämvikt stannar B med 80,3287 % och sparar annars bara 5 och 6.')
para('Det är den enda handen där de två bästa svar vi använder skiljer sig. Ett extrakast med en separat tärning kan ge en grov approximation. För exakt blandning kan man behöva flera kast.')
page('WP21    /    BEVIS','Varför blandningen är optimal')
para('Sätt p till sannolikheten att A har par kvar efter sin nolla. För varje fast strategi hos B är A:s matchvärde linjärt i p. B väljer det lägsta värdet. Den resulterande kurvan är konkav och har 74 linjära segment.',True)
data=list(csv.DictReader(open('curve.csv')))
X=lambda p:78+450*p
Y=lambda a:363-2700*(a-.48)
for n in [48,50,52,54]:
 yy=Y(n/100);box(76,yy,458,.6,'#c9d6cb');tx(70,yy+3,str(n)+' %','R',10,mut,True)
for n in (0,25,50,75,100):tx(X(n/100)-8,382,str(n)+' %','R',10,mut)
p=.4115961503014887
box(X(p),Y(.53997981671),1,363-Y(.53997981671),red)
for r in data:
 a,b,u,v=[float(r[k]) for k in ('from_p','to_p','payoff_pair','payoff_house')]
 c.setLineWidth(2);c.setStrokeColor(HexColor(g));c.line(X(a),H-Y(v+a*(u-v)),X(b),H-Y(v+b*(u-v)))
tx(78,180,'A:s matchvärde','B',10,g);tx(X(p)+8,197,'41,1596 % par','B',11,red)
tx(78,402,'Sannolikhet att A har par kvar','B',10,g);y=437
table([['B:s beslut vid 1 1 1 5 6','A har par kvar','A har kåk kvar'],['Stanna','54,018721 %','53,983474 %'],['Spara 5 och 6','53,913291 %','54,057224 %']],26)
para('Varje rad i tabellen är ett helt svar från B, räknat före första kastet. Just vid den angivna handen skiljer sig svaren. Deras linjer skär varandra där p = 262089768300816 / 636764382049829.')
para('Undre gräns. Vid detta p ger en fullständig maximering för B ett värde på 53,99798167 % för A. A kan alltså garantera minst så mycket. Beräkningen omfattar alla lagliga omslag och A:s optimala sista tur efter B:s observerade resultat.')
para('Övre gräns. Om B använder första raden med sannolikhet 511504368332281 / 636764382049829 ger båda kolumnerna exakt samma värde. A kan då inte få mer. Linjerna har strikt motsatt lutning. Varje annat p ger lägre garanti.')
page('WP21    /    TVÅ HELA OMGÅNGAR','När en frivillig nolla lönar sig')
para('Vi backar till början av omgång 14. A leder med två. B har tretal och Yatzy. A har par och kåk. Båda känner till dessa fyra rader. Därefter ser man bara ökningen av varandras totaler. Tärningarna och radvalen är privata. B spelar först i båda omgångarna.',True)
sub('En nolla kan ha två olika orsaker')
para('När B skriver noll i jämvikten är det Yatzy som stryks. A kastar nu själv. Om alla tärningar är olika blir det noll hur A än väljer. Men även med 1 1 2 3 4 väljer A att skriva noll på kåk. Då förblir par ledigt.')
table([['Med ett par ettor som högsta par','A:s matchvärde'],['Ta två poäng på par och avslöja kåk som sista rad','53,5050 %'],['Stryk kåk i den dolda jämvikten','53,9980 %'],['Stryk kåk om raden visas öppet','48,2555 %']],26)
para('Med öppna kort tar A två poäng. När bara ökningen syns är en frivillig nolla bättre. B känner till möjligheten, så effekten finns kvar även vid rationellt motspel.')
sub('Varför dyker nu 6,30 % upp?')
para('Efter B:s nolla ger A:s optimala kast en tvingad nolla i 1,75755 % av turerna och en frivillig nolla i 1,04137 %. De frivilliga lämnar alltid par kvar. För att få rätt blandning bland samtliga nollor behöver A därför stryka kåk mycket mer sällan när alla fem är olika.')
eq('1,75755 × q + 1,04137 = (1,75755 + 1,04137) × 0,411596     ger     q ≈ 6,30 %')
para('Jämvikten bestämmer den samlade fördelningen. Här används samma q för alla tvingade nollor. Flera fördelningar över privata händer kan ge samma signal.')
sub('Värdet före första kastet')
table([['A:s startpunkt','Öppet','Dolt','Skillnad i procentenheter'],['Efter B:s nolla, innan A kastar','76,3578 %','76,4268 %','+0,0690'],['Båda har två rader kvar','64,3139 %','64,3478 %','+0,0339']],24)
para('En stor effekt i ett sällsynt beslut och en liten effekt utslagen över hela slutspelet kan alltså samexistera.')
page('WP21    /    KONTROLL','Vad måste verifieras?')
para('Vi söker ett jämviktspar i ett ändligt nollsummespel. För att styrka värdet räcker det att visa att ingen av spelarna tjänar på att ensam byta strategi. Vi gör inga antaganden om felbedömningar eller okunnighet hos motståndaren.',True)
sub('1. Sista turen för båda')
para('För varje möjlig poäng på B:s tretal optimeras A:s sista tur för matchpoäng, med par respektive kåk kvar. B väljer sedan bästa sätt att spara utifrån sannolikheten för respektive rad. Alla värden beräknas med heltal och bråk. Överflödiga tärningar räknas som identiska kopior så att varje tur har nämnaren 6^15 före förkortning, med ytterligare faktor två för oavgjort.')
sub('2. A:s näst sista tur')
para('Par och kåk kan båda ge exakt 0, 8 eller 12. För varje sådan signal fixeras ett svar från B. A:s alla kast och radval optimeras mot detta svar. Därefter räknas sannolikheterna för de två möjliga raderna om från A:s faktiska spel. Koden verifierar att B:s val fortfarande är optimalt mot dessa sannolikheter.')
para('När B har tretal och A leder med två är sannolikheten att A har par kvar efter +8 ungefär 5,84 %. Efter +12 är den 2,55 %. För nollan används blandningen på sidan 3. Övriga positiva ökningar avslöjar raden direkt.')
sub('3. B:s näst sista tur')
para('B:s enda tvetydiga ökning är noll. Om B i hemlighet behåller Yatzy i stället för tretal vid noll och sedan spelar bästa möjliga svar får A minst 95,3971 % mot denna avvikelse, jämfört med 76,4268 % i jämvikt. B vill minimera A:s värde. Övriga signaler har entydig rad och optimeras baklänges.')
sub('4. Behöver man verkligen extra slump?')
para('I det fristående nollspelet behövs privat slump om handen är allmänt känd och spelaren saknar andra hemliga observationer. Även en enda privat tur med högst 15 tärningsutfall har bara 470 184 984 576 lika sannolika grundutfall. Det räcker inte för att exakt åstadkomma den förkortade nämnaren 636 764 382 049 829. Tidigare privat spelhistorik eller nya kast ändrar förutsättningarna.')
para('Detta är ett existensresultat för ett bestämt slutspel. Frekvens och värde i hela partier med dolda protokoll återstår att undersöka.',True)
close();c.save()
