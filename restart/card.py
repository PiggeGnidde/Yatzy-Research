from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor
for name,ext in [('R',''),('B','-Bold')]:fm.registerFont(TTFont(name,'/usr/share/fonts/truetype/dejavu/DejaVuSans'+ext+'.ttf'))
c=Canvas('Yatzy-rekordjakt.pdf',pagesize=(490,726))
c.setTitle('Rekordjakt i svensk Yatzy')
def txt(x,y,s,size=11,b=False,color='#153433'):
 f='B' if b else 'R'
 if x+fm.stringWidth(s,f,size)>481:print('wide',s)
 c.setFont(f,size);c.setFillColor(HexColor(color));c.drawString(x,726-y,s)
def head(i,title):
 c.setFillColor(HexColor('#075244'));c.rect(0,640,490,86,fill=1,stroke=0)
 txt(24,27,'SVENSK YATZY     /     APPLIED ABSURD MATHEMATICS',9,1,'#ffdb85')
 txt(435,27,str(i)+' / 2',9,1,'#ffdb85')
 txt(24,65,title,22,1,'#ffffff')
def block(y,title,lines):
 txt(24,y,title,13,1,'#065a4a')
 for i,s in enumerate(lines.split('|')):txt(24,y+20+i*16,s,10.6)
def tab(y,xs,s):
 for i,row in enumerate(s.split('|')):
  yy=y+21*i;c.setFillColor(HexColor('#e5f1ed' if i%2==0 else '#f7f8f6'));c.rect(24,726-yy-16,442,21,fill=1,stroke=0)
  for x,s in zip(xs,row.split('/')):txt(x,yy+10,s,10,i==0)
head(1,'När ska du börja om?')
block(117,'Första kastet i ett nytt parti med gratis omstart','Fortsätt om du har minst tre lika eller alla fyra valörerna 2, 3, 4, 5.|Ett högt par räcker också. Vid mål 300 och 320 räcker ett par femmor|eller sexor. Vid mål 340 krävs ett par sexor. Börja annars om.|Regeln stämde för alla 252 sorterade händer vid alla tre målen.')
block(214,'Vad gör du med tärningarna?','Siffror utan radnamn är de tärningar du sparar inför nästa kast.')
tab(253,[32,132,244,354],'Första kast/Mål 300/Mål 320/Mål 340|1 2 3 4 6/Omstart/Omstart/Omstart|2 2 3 4 5/2345/2345/2345|1 1 3 5 5/55/55/Omstart|1 5 5 6 6/66/66/66|2 2 2 6 6/222/222/66|5 5 5 6 6/555/Kåk 27/Kåk 27|5 5 6 6 6/666/666/666|5 5 5 5 5/Yatzy 50/Yatzy 50/Femmor 25|6 6 6 6 6/Yatzy 50/Yatzy 50/Sexor 30')
block(493,'När tio rader är ifyllda','Två exempel med säkrad bonus. Tabellen visar minsta poäng du ska|ha inklusive bonus för att fortsätta innan du kastar i omgång 11.|I båda fallen återstår Fyrtal, Stor stege, Kåk, Chans och raden nedan.')
tab(568,[32,216,300,384],'Femte lediga raden/300/320/340|Yatzy/183/191/193|Två par/191/205/218')
block(661,'Exempel med 200 poäng och mål 320','Fortsätt om Yatzy återstår i exemplet. Börja om med Två par kvar.|Vilka rader du har kvar kan alltså avgöra beslutet vid exakt samma poäng.')
c.showPage()
head(2,'Tid till första träff')
block(116,'Minimera antalet kast tills ett färdigt protokoll når målet','Ett kast kostar en enhet oavsett hur många tärningar du slår om.|Skriv direkt utan extra kostnad när du vill avsluta omgången.|Med omstartskostnad 2 tar varje ny start lika lång tid som två kast.')
tab(192,[32,99,246,346],'Mål/Spela klart, c = 0/Omstart 0/Omstart 2|300/274/200/233|320/916/562/681|340/17 190/7 916/10 421')
block(307,'Andel av alla startade försök som avbryts','Procentsatserna avser det första kastet respektive hela omgång 1.|Den sista kolumnen inkluderar avbrott vid samtliga tre kast.')
tab(367,[32,115,238,350],'Mål/Omstartskostnad/Kast 1/Omgång 1|300/0/44,0 %/76,5 %|320/0/44,0 %/78,7 %|340/0/57,1 %/81,0 %|300/2/0,0 %/28,8 %|320/2/0,0 %/45,1 %|340/2/0,0 %/49,2 %')
block(551,'Så beräknades strategin','Bellman jämför att skriva på en ledig rad, slå om en valfri del av handen|och börja om. Ett försök får värdet R vid träff och noll vid miss minus|antalet kast. Välj R så att bästa förväntade nettovärde är lika med|omstartskostnaden c. Då är R − c den förväntade tiden från första start.|Utan avbrott krävs minst ett kast för varje kvarvarande rad även vid|omöjligt mål. En ny start efter avslutat eller avbrutet försök kostar c.')
txt(24,696,'Svenska regler   •   15 rader   •   50 bonuspoäng vid 63   •   Oberoende tärningar',9,1)
c.save()
