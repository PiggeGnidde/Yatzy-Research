from reportlab.pdfgen import canvas
from reportlab.lib.pagesizes import A4,landscape
from reportlab.lib.units import mm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor as C
import sys
for k,f in [('r',''),('b','-Bold')]:pdfmetrics.registerFont(TTFont(k,'/usr/share/fonts/truetype/dejavu/DejaVuSans'+f+'.ttf'))
W,H=landscape(A4);c=canvas.Canvas(sys.argv[1] if len(sys.argv)>1 else 'Bellman-Mk1.pdf',pagesize=(W,H))
c.setTitle('Bellman Mk I  /  Lödfria prototypen • Rev A')
ink='#102938';teal='#006E66';paper='#F6F5EE';gold='#FFBF53';red='#A83824';gray='#48616C';white='#FFFFFF';mint='#B3F0DA'
def box(x,y,w,h,col,r=0):
 c.setFillColor(C(col));c.roundRect(x,H-y-h,w,h,r,fill=1,stroke=0)
def t(x,y,s,z=10,col=ink,b=0,a='l'):
 c.setFillColor(C(col));c.setFont('b' if b else 'r',z);{'l':c.drawString,'c':c.drawCentredString,'r':c.drawRightString}[a](x,H-y,str(s))
def line(x,y,X,Y,col=gray,w=.75):
 c.setStrokeColor(C(col));c.setLineWidth(w);c.line(x,H-y,X,H-Y)
def dot(x,y,r,col,stroke=0):
 c.setFillColor(C(col));c.setStrokeColor(C(col));c.setLineWidth(.65);c.circle(x,H-y,r,fill=1-stroke,stroke=stroke)
def para(x,y,ss,z=10,g=15,col=gray):
 for i,s in enumerate(ss.split('|')):t(x,y+i*g,s,z,col)
def page(i,title,sub):
 box(0,0,W,H,paper);box(0,0,W,7,teal);t(31,30,'BELLMAN'+'    /    MK I       +       BJÄRRED     •     PROTOTYP A',9,teal,1);t(W-31,30,'FOUR1    /    iCE40 HX8K      •      %02d   /   05'%i,9,teal,1,'r')
 t(30,65,title,24,ink,1);t(31,86,sub,10,gray);line(30,557,W-30,557);t(31,575,'YATZY RESEARCH     /     27 DEC 2026                                      UNDERLAG FÖR BÄNKPROV     •     EJ FYSISKT VERIFIERAT',8,gray,1)
def end():c.showPage()
def die(x,y,w,n):
 box(x,y,w,w,mint if n==3 else white,w*.17)
 for i in {1:[4],3:[0,4,8],5:[0,2,4,6,8],6:[0,2,3,5,6,8]}[n]:dot(x+w*(.23+.27*(i%3)),y+w*(.23+.27*(i//3)),w*.076,ink)
def screen(x,y,k,big):
 w,h,a,d=(189.32,120.24,154.56,86.94) if big else (143.4,91.46,110.4,62.1)
 box(x-w*k/2,y-h*k/2,w*k,h*k,'#10181D',4)
 x-=a*k/2;y-=d*k/2;u=a*k/154.56
 box(x,y,a*k,d*k,'#073F42')
 def txt(i,j,s,z,col=white):t(x+i*u,y+j*u,s,z*u,col,1)
 txt(6,9,'BENGT    146',5);txt(96,9,'FOUR1    151',5,mint)
 for i,n in enumerate([6,5,3,3,1]):die(x+(6+29*i)*u,y+16*u,26*u,n)
 txt(6,52,'KAST  1 / 3',4.4);txt(79,52,'SPARADE    3  +  3',4.4,mint)
 for j,s in enumerate(['KÅK','CHANS   18','FLER RADER']):
  box(x+(5+49*j)*u,y+60*u,46*u,21*u,gold if j==2 else teal,4);txt(9+49*j,73,s,4.7,ink if j==2 else white)
def button(x,y,k,n):
 for r,col in [(17.5,'#081822'),(16,white if n else mint),(13,'#C6D3D7' if n else '#009976'),(11.9,white if n else '#34DE94')]:dot(x,y,r*k,col)
 t(x,y+2*k,str(n or 'KASTA'),(6 if n else 4.4)*k,ink,1,'c')
page(1,'Sex knappar och ett fönster mot logiken','Förslag med 7 tum i liggande läge. Fronten är 340 × 210 mm. Alla angivna panelmått är i millimeter.')
k=1.69
def X(x):return 31+x*k
def Y(y):return 120+y*k
box(31,127,340*k,210*k,'#8DA09C',15);box(31,120,340*k,210*k,ink,15)
for x in [9,331]:
 for y in [10,200]:dot(X(x),Y(y),3,'#789299')
screen(X(124),Y(78),k,True)
box(X(246),Y(38),84*k,80*k,'#8AB5BA',8);box(X(248),Y(40),80*k,76*k,'#163B45',7)
box(X(255.5),Y(44.5),65*k,67*k,'#A8372B',4)
for j in range(12):
 for x in [259,315]:dot(X(x),Y(49+j*5.2),1.6,gold)
box(X(273),Y(65),30*k,26*k,'#202B32',3);t(X(288),Y(80),'iCE40',10,white,1,'c');dot(X(307),Y(54),3,mint)
t(X(288),Y(131),'FOUR1    /    FPGA',9,mint,1,'c')
for i,x in enumerate([30,77,124,171,218,292]):button(X(x),Y(175),k,(i+1)%6)
for i,s in enumerate(['FRONT','SKÄRM','FÖNSTER','KNAPPAR']):
 y=137+i*89;t(624,y,s,10,teal,1);para(624,y+17,['340 × 210 × 95 utvändigt|95 är föreslaget låddjup.|Prova med en kartong först.','Centrum (124, 78)|Glas ovanpå fronten.|Pi monteras på baksidan.','Centrum (288, 78)|84 × 80 fri sikt i klar akryl.|Rita av kortets fästhål.','Hål Ø28, krage Ø35|Centrum på y = 175.|Se mallen på sidan 4.'][i],9.5,14)
para(31,503,'Origo i övre vänstra hörnet, x åt höger och y nedåt. Illustration av spelvyn, ingen färdig programvara.|Lämna plats för kontakter, distanser och luft under korten. Lägg USB-kortet bakom knappraden utan kontakt med brytarna.|Gör genomföringar efter provpassning. Glasets yttermått är inte håltagningsmått.',10,16)
end()
page(2,'Två kablage till samma PGM1','Raspberry Pi 3 Model B, J8  →  Olimex iCE40HX8K-EVB, rev B1. Fysiska stiftnummer i fetstil. Alla signaler har 3,3 V logik.')
def head(x,y,rows,cols):
 box(x,y,cols[-1],22,ink,3)
 for i,a in enumerate(rows):t(x+cols[i]+7,y+15,a,8.5,white,1)
cols=[0,68,154,223,352,536]
head(30,104,['PGM1','NÄT','J8','Pi / BCM','ANVÄNDNING'],cols)
data=[('1','3V3_E1','–','Ej ansluten','Ingen matning mellan korten'),('2','GND','14','Jord','Båda lägena'),('3','RxD  L11','8','GPIO14 / TXD','Spel • Pi sänder'),('4','TxD  T16','10','GPIO15 / RXD','Spel • Pi tar emot'),('5','CDONE','16','GPIO23 / IN','Valfri status • läs enbart'),('6','CRESET','11','GPIO17','Program • låg för reset'),('7','SDI','21','GPIO9 / MISO','Program • flash DO till Pi'),('8','SDO','19','GPIO10 / MOSI','Program • Pi till flash DI'),('9','SCK','23','GPIO11 / SCLK','Program • klocka'),('10','SS_B','24','GPIO8 / CE0','Program • aktiv låg')]
for i,row in enumerate(data):
 y=126+i*24;box(30,y,536,23,white if i%2==0 else '#E4EEEA')
 for j,s in enumerate(row):t(37+cols[j],y+16,s,9.3,ink,j in [0,2])
t(591,120,'PGM1  /  LOGISK VY',10,teal,1)
for i in range(5):
 for j in range(2):
  n=2*i+j+1;x=653+j*66;y=148+i*28;dot(x,y,12,gray if n<=2 else teal if n<=4 else ink);t(x,y+3.4,n,9,white,1,'c')
para(590,292,'Leta upp markeringen för stift 1|på kortet. Vrid hela schemat efter|markeringen. Gissa inte utifrån hur|uttaget ser ut i en produktbild.',9.7,14)
line(30,379,811,379)
t(31,400,'A    /    PROGRAMMERA FLASH',11,teal,1);t(435,400,'B    /    SPELA VIA UART',11,teal,1)
para(31,421,'Anslut PGM1 2 och 6–10. Stift 5 är valfritt.|Håll CRESET låg medan Pi:n styr SPI. Läs flash-ID|och spara originalinnehållet före första skrivning.|Verifiera genom återläsning. Släpp SPI till högimpedans|före resetfrisläpp. Vid osäkerhet stäng av båda|korten innan FPGA:n får starta från flash.',9.6,15)
para(435,421,'Strömlöst byte. Koppla bort 5–10. Behåll 2 och anslut|3 och 4. Aktivera UART och stäng av seriell konsol.|Pi använder /dev/serial0. Föreslagen fart är 115200 8N1.|Testa med en enkel ekofunktion före Four1. En UART-|modul och en kortspecifik stiftfil återstår. Anslut aldrig|en RS-232-port direkt till dessa stift.',9.6,15)
t(31,535,'OBS    •    Använd flashläget som levererat. Direkt SRAM-laddning kräver ändringar av R9 och R19 på rev B1.',10,red,1)
end()
page(3,'Kablage, montering och första prov','Montera på isolerande distanser. Gör alla kabelbyten med båda nätadaptrarna urdragna. Använd aldrig 5 V på en signalledning.')
def block(x,y,w,a,b,col=ink):
 box(x,y,w,49,col,6);t(x+w/2,y+20,a,11,white,1,'c');t(x+w/2,y+36,b,9,white,0,'c')
for x,X1,s in [(186,302,'DSI + J8'),(487,632,'PGM1'),(186,302,'USB-A'),(487,632,'6 kabelpar')]:
 y=146 if s in ['DSI + J8','PGM1'] else 238;line(x,y,X1,y,teal,2);t((x+X1)/2,y-8,s,9,teal,1,'c')
block(31,121,155,'Touch Display 2','5 eller 7 tum',teal);block(302,121,185,'Raspberry Pi 3B','5 V via micro-USB');block(632,121,179,'Olimex HX8K','5 V via PWR1')
block(31,213,155,'Pi 3B','Ledig USB-port');block(302,213,185,'Joy-IT SBC-ZDE','USB-spelkontroller',teal);block(632,213,179,'6 arkadknappar','COM och NO')
for i,(a,b) in enumerate([
('01    /    Bild och touch','Anslut den medföljande 15–15-poliga bandkabeln|till DISPLAY, inte CAMERA. Lås kontakterna enligt|Pi-guiden. Skärmens röda ledning går till J8 stift 2|och svart till stift 6. Håll övriga stift i kontakten fria.'),
('02    /    Separat ström','Pi får sin egen micro-USB-adapter. Olimex får 5 V DC,|5,5 × 2,1 mm med plus i centrum. Kontrollera märkning|och polaritet före inkoppling. Endast signaljord mellan|korten. Undvik att driva signaler till ett avstängt kort.'),
('03    /    Fysiska knappar','Ta sex av kabelparen med 4,8 mm hylsor. Anslut till|sex knappingångar i ordning. Vit 1–5 från vänster,|grön 6 för kast. Lämna NC fritt. Testa USB-händelser|och spärra omtryck tills knappen har släppts.'),
('04    /    Bänkprov före låda','Starta Pi med Raspberry Pi OS på microSD. Testa|touch och USB innan PGM1 ansluts. Prova Olimex|separat med fabriksbilden. Kontrollera revision,|stift 1, kontaktpassning och kabelräckvidd.')]):
 x=31+i%2*405;y=300+i//2*112;t(x,y,a,11,teal,1);para(x,y+20,b,9.7,15)
box(30,504,781,38,'#F9E6CB',5);t(40,519,'LÖDFRITT    •    Tryck bara på färdiga kontaktdon. Ta aldrig i med kraft.',10,red,1)
t(40,534,'Använd 15 cm för SPI på bänken. Mät UART-vägen före köp av längre kablar. Vänd PGM1 mot Pi:n.',9.5,ink)
end()
page(4,'Prova storleken på köksbordet','Skriv ut på liggande A4, 100 % eller faktisk storlek. Stäng av Anpassa till sida. Kontrollera linjalen innan du borrar.')
# Screen comparison uses two actual-size active rectangles. Cover the bezel outside each active area.
def area(x,y,big):
 w,h=(154.56,86.94) if big else (110.4,62.1)
 c.saveState();p=c.beginPath();p.rect((x-w/2)*mm,H-(y+h/2)*mm,w*mm,h*mm);c.clipPath(p,stroke=0);screen(x*mm,y*mm,mm,big);c.restoreState()
area(90,85,True);area(229,85,False)
t(90*mm,108,'7 TUM     /     AKTIV YTA 154,56 × 86,94 mm',10,teal,1,'c');t(229*mm,145,'5 TUM     /     110,4 × 62,1 mm',10,teal,1,'c')
t(90*mm,385,'Glas 189,32 × 120,24 mm   •   Tärning 26 mm',9,gray,0,'c');t(229*mm,347,'Glas 143,4 × 91,46 mm   •   Tärning 18,6 mm',9,gray,0,'c')
t(34,418,'BORRMALL     /     Ø28 mm     •     KNAPPRADENS CENTRUM 35 mm FRÅN FRONTENS NEDERKANT',9.5,teal,1)
for i,x in enumerate([30,77,124,171,218,292]):
 xx=(x-12.5)*mm;yy=476
 dot(xx,yy,14*mm,ink,1);line(xx-9,yy,xx+9,yy);line(xx,yy-9,xx,yy+9);t(xx,yy-15,str(i+1) if i<5 else 'KASTA',8,teal,1,'c');t(xx,531,'x = '+str(x),8,ink,0,'c')
line(35,548,35+100*mm,548,ink,1.3)
for i in range(11):line(35+i*10*mm,542,35+i*10*mm,553)
t(335,551,'100 mm kontrollmått   •   Märk ut första centrum 30 mm från vänster kant.',9,ink)
end()
page(5,'Beställningsunderlag och källor','Klicka på produktnamnen för butikssidorna. Prisbild i SEK inklusive moms, utan frakt. Välj en av de två skärmarna.')
head(31,103,['PRODUKT  /  ELECTROKIT','ANTAL','BELOPP','FUNKTION'],[0,262,320,403,781])
items=[
('Olimex iCE40HX8K-EVB','olimex-ice40hx8k-fpga-utvecklingskort','549','FPGA med monterad PGM1 krävs'),
('Raspberry Pi 3 Model B','raspberry-pi-3-1gb-model-b','439','Spel, USB och programmering'),
('microSDHC 32 GB','minneskort-microsdhc-32gb-verbatim','129','Kortläsare behövs om datorn saknar sådan'),
('Micro-USB 5 V 3 A','micro-usb-power-supply-15-w','119','Pi inklusive skärm, kontrollera underspänning'),
('DC 5 V 2,4 A','batterieliminator-5v-2.4a-12w','99','Endast Olimex'),
('Dupont hona–hona 15 cm','labbsladd-20-pin-15cm-hona/hona','49','20 ledare, individuella 2,54 mm hylsor krävs'),
('Touch Display 2  •  5 tum','raspberry-pi-touch-display-2-5portrait','579','Kompakt alternativ'),
('Touch Display 2  •  7 tum','raspberry-pi-touch-display-2','929','Rekommenderad för bordsspel'),
('USB-arkadkontroller','spelkontroller-arkad-usb-20-ingangar','149','Valfri fysisk panel, inklusive kablage'),
('Arkadknapp Ø35 vit','tryckknapp-arkad-35mm-vit','327,75','5 × 65,55 för att spara tärningar'),
('Arkadknapp Ø35 grön','tryckknapp-arkad-35mm-gron','69','Kasta')]
def link(x,y,label,url,z=9.5):
 t(x,y,label,z,teal,1);c.linkURL(url,(x,H-y-3,x+pdfmetrics.stringWidth(label,'b',z),H-y+11),relative=0)
for i,(a,u,p,b) in enumerate(items):
 y=126+i*21;box(31,y,781,20,white if i%2==0 else '#E4EEEA')
 link(38,y+14,a,'https://www.electrokit.com/'+u);t(302,y+14,5 if i==9 else 1,9.5);t(358,y+14,p,9.5);t(441,y+14,b,9.5)
t(31,380,'Grund 1 384 kr      /      Med 5 tum 1 963 kr      /      Med 7 tum 2 313 kr      /      Fysiska knappar +545,75 kr',11,ink,1)
para(31,402,'Kapsling, akryl, distanser, skruv, dragavlastning, eventuell kortläsare och längre kablar tillkommer. Provmontera först.|En låda kan byggas av en färdigborrad panel och skruvade distanser. Fäst aldrig en bar krets direkt mot metall.',9.6,15)
t(31,448,'TEKNISKA UNDERLAG    /    KLICKBARA LÄNKAR',10,gray,1)
links=[('Olimex rev B1 • schema, PGM1 och flash','https://www.electrokit.com/upload/quick/93/63/cd04_iCE40HX8K-EVB_Rev_B1.pdf'),('Pi 3B • schema för J8','https://pip-assets.raspberrypi.com/categories/520-raspberry-pi-3-model-b/documents/RP-008340-DS-1-raspberry-pi-3-b-reduced-schematics.pdf'),('Touch Display 2 • mekaniska mått','https://pip-assets.raspberrypi.com/categories/1083-raspberry-pi-touch-display-2/documents/RP-009106-MM-8-touch-display-2-product-brief.pdf'),('Touch Display 2 • monteringsguide','https://www.raspberrypi.com/documentation/accessories/touch-display-2.html'),('Joy-IT • kablage med 4,8 mm hylsor','https://www.electrokit.com/upload/product/41017/41017646/SBC-ZDE-Datasheet.pdf'),('Programmering via SPI • exempel för Odroid','https://github.com/tomek-szczesny/ice40hx8k-evb-prog-if')]
for i,(a,b) in enumerate(links):link(31+395*(i%2),469+20*(i//2),a,b)
t(31,540,'Pinntabellen gäller B1. Stift 11 och 16 är projektets egna GPIO-val. Anpassa programvaran till dessa innan den körs.',9.6,red,1)
end();c.save()
