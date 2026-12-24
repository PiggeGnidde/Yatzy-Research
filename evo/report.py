from analyze import *
assert len(data)==16
from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics as pm
from reportlab.pdfbase.ttfonts import TTFont
for f,n in [('r','Sans'),('b','Sans-Bold'),('s','Serif-Bold')]:pm.registerFont(TTFont(f,'/usr/share/fonts/truetype/dejavu/DejaVu'+n+'.ttf'))
c=Canvas('Yatzy-regelkurvan.pdf',pagesize=(595,842));c.setTitle('Yatzy • Hur många regler behövs?')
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
 box(0,0,595,102,G);t(32,23,'APPLIED ABSURD MATHEMATICS     /     YATZY','b',10,gold);t(562,23,str(i)+'   /   3','b',10,gold,True)
 t(31,59,title,'s',24,'#ffffff');t(32,84,sub,'r',10,'#ffffff')
def foot():
 box(32,800,531,1,G);t(32,820,'SVENSK YATZY     /     15 RADER     /     50 BONUSPOÄNG VID 63','b',9,G);c.showPage()
def lines(y,l):
 for i,z in enumerate(l):t(32,y+15*i,z)
main=[5,10,15,20,30,50,100]
cross=min(k for k in data if data[k][1]<5);safe=min(k for k in data if data[k][5]>P-5)
head(1,'Hur många regler behövs?','En miljon nya spel per modell. Målet är minst 243,44 poäng i snitt.')
t(32,136,'Förlust mot optimal strategi','s',16,G)
t(32,155,'Poäng per parti. Lägre är bättre. Punkterna är uppmätta modellresultat.','r',10,gray)
x=lambda k:66+(k-5)*4.98
y=lambda v:387-v*5.25
for v in [0,5,10,20,30,40]:
 line(65,y(v),545,y(v),red if v==5 else '#D6DEDA',1)
 t(55,y(v)+3,str(v),'b',9,red if v==5 else gray,True)
for k in [5,10,15,20,30,40,50,60,70,80,90,100]:t(x(k)+5,404,str(k),'r',9,gray,True)
for a,b in zip(main,main[1:]):line(x(a),y(data[a][1]),x(b),y(data[b][1]),G,2)
for k in main:dot(x(k),y(data[k][1]),G,3.8)
t(543,422,'Antal regler, K','b',9,G,True)
for j,k in enumerate([0]+main):
 d=data.get(k);yy=439+j*25
 box(32,yy,531,25,G if not k else pale if j%2 else '#F6F8F7')
 row=['Regler','Snitt','Förlust','Bonus','Yatzy','Minst 300'] if not k else [str(k),f(d[0]),f(d[1])]+[f(v,1)+' %' for v in d[7:10]]
 for a,v in zip([91,177,261,356,441,548],row):t(a,yy+17,v,'b' if not k or a==177 else 'r',10,ink if k else '#FFFFFF',True)
box(32,662,531,79,pale)
t(45,683,'Första testade träff vid '+str(cross)+' regler','b',12,G)
t(45,705,'Med hänsyn till osäkerhet över samtliga 16 modeller klarar '+str(safe)+' regler gränsen.')
t(45,723,'Antalet gäller den här sökningen. En bättre modell kan klara sig med färre regler.')
lines(766,['K räknar två grundregler och aktiva viktade termer. Kurvan visar empirisk prestanda','inom den valda modellfamiljen. Den teoretiskt bästa kurvan kan ligga lägre.'])
foot()
head(2,'Var passerar vi fem poäng?','Extra modeller nära gränsen. Punkterna bygger på samma slumptal för rättvis jämförelse.')
x=lambda k:64+(k-40)*31.6
y=lambda v:143+(5.8-v)*121
for v in [4.6,4.8,5,5.2,5.4,5.6,5.8]:
 line(63,y(v),551,y(v),red if v==5 else '#D6DEDA');t(54,y(v)+3,f(v,1),'r',9,gray,True)
ks=sorted(k for k in data if 40<=k<=55)
for k in ks:
 d=data[k];col=G if d[5]>P-5 else red if d[6]<P-5 else '#986700'
 line(x(k),y(P-d[5]),x(k),y(P-d[6]),col,2)
 dot(x(k),y(d[1]),col,4)
 t(x(k)+6,312,str(k),'r',9,gray,True)
t(32,129,'Förlust, poäng','b',10,G)
t(543,326,'Antal regler, K','b',9,G,True)
for j,k in enumerate([0]+ks):
 d=data.get(k);yy=337+j*20
 box(32,yy,531,20,G if not k else pale if j%2 else '#F6F8F7')
 row=['Regler','Snitt','Förlust','Intervall för förlust','Bedömning'] if not k else [str(k),f(d[0],3),f(d[1],3),f(P-d[6],3)+' – '+f(P-d[5],3),'Klarar' if d[5]>P-5 else 'Över 5' if d[6]<P-5 else 'Osäkert']
 for a,v in zip([85,170,260,420,548],row):t(a,yy+14,v,'b' if not k or a==548 else 'r',10,ink if k else '#FFFFFF',True)
t(32,598,'Så läser du intervallen','s',15,G)
lines(622,['Intervallen bygger på normalapproximation med Bonferronikorrigering för 16 modeller.',
'Den gemensamma konfidensnivån är cirka 95 % eller högre. En modell får omdömet',
'”Klarar” om hela förlustintervallet ligger under fem. Referensen är 248,439989.',
'','Spridningen gäller nya tärningskast för de valda strategierna. Andra träningskörningar',
'och andra definitioner av en regel kan ge andra resultat. Närliggande modeller kan byta',
'ordning eftersom de har olika vikter och sökningen hittar lokala optima.',
'','I figuren visas de extra testen och 50-reglersmodellen. Den röda linjen är målet.'])
foot()
head(3,'Vad räknas som en regel?','Två fasta grundregler plus en regel för varje aktiv vikt. Alla modeller väljer högst värde.')
t(32,132,'Femreglersmodellen i sin helhet','s',16,G)
for i,l in enumerate(['Vid omslag får varje valör en röst per tärning som visar valören. Övriga alternativ börjar på 0.',
'Vid radval börjar varje ledig rad på sitt faktiska poängvärde.',
'Vid omslag får en valör en extra röst om den egna sifferraden är ledig.',
'Vid radval drar du av 12,875 från Chans.',
'Om bonusen ännu kan nås, dra av 30 per ny otäckt minuspoäng på en sifferrad.']):
 box(32,149+26*i,22,20,G);t(39,163+26*i,str(i+1),'b',10,'#FFFFFF');t(63,163+26*i,l,'r',9.4)
lines(298,['Räkna tre av varje valör som jämnt. Har du redan två poäng till godo och skriver två',
'fyror blir det fyra minus, varav två täcks av ditt överskott. Regel 5 ger då 60 i avdrag.',
'Avdragen påverkar bara rangordningen. Vid lika väljer du högsta valören vid omslag',
'och första lediga raden i protokollordning vid radval.'])
box(32,363,531,82,pale)
t(45,383,'Högst andel Yatzy, lägst snitt','b',12,G)
lines(0,[])
for i,l in enumerate(['Femreglersmodellen behåller alltid en enda valör. Den får Yatzy i 48,9 % av spelen,',
'men når 300 poäng bara 196 gånger på en miljon spel. Med 100 regler sjunker andelen',
'Yatzy till 39,5 % medan antalet partier med minst 300 poäng stiger till 76 637.']):t(45,401+15*i,l,'r',9.7)
t(32,478,'Sökning och kontroll','s',15,G)
lines(500,['För alla budgetar kan spelaren spara en valör, sikta på ledig stege, spara båda paren,',
'spara femmor och sexor eller fyror till sexor, behålla allt eller slå om allt. Kandidatlistan',
'och definitionerna av särdragen är gemensamma. De räknas inte som aktiva vikter.',
'','Åtta evolutionslinjer muterade vikter och regelurval. Bellmanmotorn gav träningssignalen',
'genom att värdera förlorade poäng per beslut. De större modellerna beskars sedan en',
'regel i taget med ny optimering. För utvalda budgetar jämfördes kandidater på 30 000',
'valideringsspel. Sluttestet använde ett annat slumptalsfrö och ingen Bellmantabell.',
'','Varje regel kan gälla flera valörer och innehålla ett sammansatt villkor. De större',
'strategierna kräver många jämförelser och decimalvikter. Den tidigare listan med',
'19 mänskliga tumregler hade ett annat räknesätt och är därför ingen punkt på kurvan.',
'','Källkod, villkor, valda vikter och resultat per modell finns i det medföljande arkivet.'])
foot();c.save()
