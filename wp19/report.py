from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics as pm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor
from reportlab.lib.utils import simpleSplit
import glob,csv
for f,t in [('R','lato/*400Regular'),('B','lato/*700Bold'),('T','cormorant-garamond/*700Bold')]:pm.registerFont(TTFont(f,glob.glob('/usr/share/fonts/truetype/artifacts/'+t+'.ttf')[0]))
W,H=595,842
c=Canvas('Yatzykatekesen.pdf',pagesize=(W,H))
title='Allt du inte visste om Yatzy och aldrig trodde du skulle få reda på'
c.setTitle(title)
g='#104537';ink='#193932';mut='#49665c';red='#994428';paper='#fbfaf5';gold='#ffcd68';white='#ffffff';pno=0
def box(x,y,w,h,col):
 c.setFillColor(HexColor(col));c.rect(x,H-y-h,w,h,fill=1,stroke=0)
def tx(x,y,s,f='R',z=11,col=ink,right=False):
 c.setFillColor(HexColor(col));c.setFont(f,z)
 assert pm.stringWidth(s,f,z)<=(x if right else W-x)-12,(s,z)
 (c.drawRightString if right else c.drawString)(x,H-y,s)
def page(tag,name):
 global y,pno
 if pno>1:close()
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
box(0,0,W,H,g)
tx(44,59,'APPLIED ABSURD MATHEMATICS     /     TEKNISK RAPPORT     1.0','B',11,gold)
for i,l in enumerate(['Allt du inte visste','om Yatzy och aldrig','trodde du skulle','få reda på']):tx(43,174+i*62,l,'T',55,white)
for i,v in enumerate([3,3,4,5,6]):
 x=46+86*i;c.setFillColor(HexColor(paper if i>1 else gold));c.roundRect(x,351,68,68,10,fill=1,stroke=0)
 for j in {3:[0,4,8],4:[0,2,6,8],5:[0,2,4,6,8],6:[0,2,3,5,6,8]}[v]:
  c.setFillColor(HexColor(g));c.circle(x+15+19*(j%3),404-19*(j//3),5,fill=1,stroke=0)
tx(44,560,'Ska du slå om de två treorna?','T',30,gold)
tx(45,590,'Det beror på vad den andre har kvar. Se sidan 10.','R',14,white)
tx(45,760,'Yatzyexperiment, julafton 2026','B',13,white)
tx(45,785,'Från en ensam spelare till ett spel med två viljor','R',12,white)
c.showPage();pno=1
page('01    /    MODELL','Vad försöker Bellman maximera?')
para('En spelare kan få 207 poäng och ändå ha spelat väl. En annan kan nå 332 och ha fattat en rad dåliga beslut. För att skilja skicklighet från tur måste vi först bestämma vad ett bra beslut är.',True)
table([['Kapitel','Fråga','Sida'],['01  Modell','Vad är ett bra beslut?','2'],['02  Coach','Hur lär man sig strategin?','3'],['03  Extremvärden','Vad hade facit varit värt?','4'],['04  Rekordjakt','När ska man börja om?','5'],['05  Minne','Vad är en sparad tärning värd?','6'],['06  Fönster','Kan man sabotera protokollet?','7'],['07  Duell','Hur spelar man för seger?','8–10'],['08  Metod','Hur kan resultaten kontrolleras?','11']])
sub('Grundregler')
para('Fem oberoende rättvisa tärningar. Högst tre slag per tur. Inför varje omslag väljs tärningar på nytt. En av 15 lediga rader fylls, eventuellt med noll. Överdelen ger 50 i bonus vid minst 63. Par och tretal får ingå i högre antal lika. Två par och kåk kräver skilda valörer. Stegar ger 15 och 20, Yatzy ger 50. Ingen joker. Maxpoängen är 374.')
sub('Singelspelet')
para('Låt M vara lediga rader, b hittills intjänad övre summa kapad vid 63 och h handen. V är bästa återstående väntevärde före nästa tur. För sista slaget väljer vi rad j med poäng s och uppdaterad övre summa b’.')
eq('F0(h) = max över j i M av [s(j,h) + V(M utan j, b’)]')
para('Vid r omslag kvar maximeras medelvärdet av föregående steg över alla sätt att spara. Att behålla alla är tillåtet. Medelvärdet efter första slaget ger V. Slutvillkoret är 50 om b = 63 och annars 0. De 7 776 ordnade händerna kan grupperas i 252 utfall med olika sannolikheter.')
eq('Från tomt protokoll    248,439989 poäng    •    standardavvikelse 38,50')
page('02    /    COACH','Att komprimera en optimal strategi')
para('Ett beslut kostar skillnaden mellan bästa fortsättningsvärde och värdet av det du faktiskt valde. Båda förutsätter optimalt spel därefter. Summan över ett parti ger beslutsförlusten.',True)
eq('Slutpoäng = 248,44 + tur − beslutsförlust')
para('Tur är summan av värdeförändringarna när tärningarna faller. Exempel från Coach ger 248,44 − 31,77 − 9,67 = 207. Ett parti med bara 0,30 i förlust kan mycket väl sluta under 200. Vid fri omstart ändrar urvalet hur tur ska tolkas.')
sub('Bellman, ingen minns en fegis')
para('Med bara Chans och Yatzy kvar gav 5 3 3 3 3 på sista slaget 17. Stryker du Yatzy återstår 23,33 i förväntad Chans. Tar du 17 får du en ensam Yatzytur värd 2,30. Skillnaden är 4,03. Med en motståndare som leder med 40 är kalkylen en annan.')
sub('Hur många regler behövs?')
table([['Regler','Separat optimerade','Additiv heltalstrappa','Tapp i trappan']]+[[k,fmt(v),fmt(w),fmt(248.439989-w)] for k,v,w in [(5,209.557,209.458),(10,226.115,224.236),(15,235.741,232.645),(20,237.943,238.031),(30,241.322,240.734),(50,243.432,243.138),(55,243.720,243.545),(100,244.341,243.899)]])
para('En första uppsättning med 19 tumregler gav 235,45. Därefter testades viktade regler för tärningar och radval. I heltalstrappan läggs nya bidrag till tidigare kunskap. Vid 55 regler är skattat tapp 4,89. Det är en observerad nivå, ingen undre gräns för mänskligt minne.')
para('Tabellen bygger på simuleringar. En miljon partier per modell ger typiskt omkring 0,04 poäng i standardfel. Den separat tränade 50-modellen ligger därför praktiskt taget på fempoängsgränsen.')
page('03    /    EXTREMVÄRDEN','Tio poäng med perfekt spel')
para('Ett snitt säger lite om de mest absurda partierna. Vi räknade därför på fördelningen under samma strategi som maximerar medelpoängen. Ett annat sätt att bryta likvärdiga beslut kan ändra svansarna.',True)
table([['Utfall','Sannolikhet','Ungefärlig frekvens'],['Exakt 10','5,15 × 10^(−52)','1 på 1,94 × 10^51'],['Under 100','0,00144 %','1 på 69 500'],['Minst 300','9,946 %','1 på 10'],['Minst 330','0,432 %','1 på 232'],['Minst 340','0,0321 %','1 på 3 111']])
para('Tio är den lägsta slutpoängen med positiv sannolikhet i den beräknade policyn. Det är en konstruerad möjlighet. Ingen rimlig Monte Carlo-körning skulle råka hitta den.')
sub('Genie får se alla femton sluthänder')
para('Vi låser varje sluthand som Bellman faktiskt fick. Genie får i efterhand tilldela varje hand en unik rad och räknar även bonusen. En delmängdsrekursion prövar lediga rader och håller reda på övre summan. Omslagen går inte att ändra.')
table([['Experiment','Bellman','Genie','Vinst'],['En miljon parade partier','248,50','257,60','9,11'],['Utan bonus hos Bellman','183,78','216,31','32,54'],['Med bonus hos Bellman','255,84','262,29','6,45'],['Konstruerat tiopoängsparti','10','157','147'],['Konstruerat stort gap','45','342','297']])
para('När Genie räddar en missad bonus blir vinsten ofta stor. Uppdelningen efter Bellmans bonus är gjord i efterhand och anger ingen kausal effekt.')
sub('Är två 340 och ingen högre rimligt?')
para('I vår WYT-modell måste Chans användas före en strykning. Vid hypotetiska 5 000 oberoende partier fick det exakta mönstret 1,97 % sannolikhet. En delad topp med precis två resultat på någon nivå från 329 gav cirka 12 %. Antalet relevanta partier är okänt. Ett mönster valt efter observation är inget färdigt signifikanstest.')
page('04    /    REKORDJAKT','När ska man kasta in handduken?')
para('Om målet är att få minst 340 så fort som möjligt kan en lovande runda vara värd att spela vidare även om den har lägre förväntad slutpoäng än en säkrare runda. Varje kast har en alternativkostnad.',True)
sub('Förväntat antal kast tills målet nås')
table([['Mål','Spela alltid klart','Fri omstart','Omstart kostar två kast'],['300','273,6','200,1','234,8'],['320','915,5','561,8','683,0'],['340','17 189,7','7 916,5','10 423,3']])
para('Varje kolumn optimerar för sitt mål. Vid fri omstart söker vi väntetiden R där bästa förväntade nettovärde per försök är noll. En träff betalar R, varje kast kostar ett. Ett försök kan avbrytas när fortsättningsvärdet blir negativt.')
sub('Blitz med fast kastbudget')
para('I Blitz räknas bästa färdiga parti. Rekordet börjar på noll. Vid varje ny start väljer den dynamiska varianten en av 13 spelstilar efter rekord och återstående kast. Den låsta jämförelsen känner totalbudgeten och aktuellt rekord, men läser inte av nedräkningen.')
table([['Kast','Snittstrategi','Låst','Dynamisk','Klockans värde'],['100','270,02','270,19','270,88','0,68'],['250','291,77','297,39','299,27','1,88'],['500','305,59','315,11','316,18','1,07'],['1 000','314,83','325,58','326,04','0,47'],['5 000','327,74','337,74','337,88','0,13']])
para('Värdena är förväntade rekord från skattade fördelningar av poäng och kaståtgång. Spelstilen byts mellan försök. Optimum över alla tänkbara beslut mitt i en runda återstår att beräkna. Exemplet med 332 på 250 kast är ett enskilt utfall.')
sub('Topplistan och den osynliga nämnaren')
para('En dålig start som raderas saknas bland avslutade partier. Även bland de avslutade syns bara de tio högsta. För att skatta spelstyrka behövs en modell för avbrott och en modell för poäng. Registrera starter, avbrott, läge och beslut separat.')
page('05    /    MINNE','När tärningarna minns')
para('Du skriver fyra sexor på fyrtal. Vad händer om du får flytta dem till nästa tur? Då kan samma sexor först betala för fyrtal och sedan hjälpa dig till Yatzy eller bonus.',True)
para('Den första turen börjar som vanligt. Vid varje radval förs ett antal tärningar över. Resten slås om till nästa första hand. Därefter är alla fem fria för två omslag. Tabellen visar optimalt förväntat slutresultat.')
table([['Antal k','Välj högst k','Välj exakt k','Slumpa exakt k'],['0','248,44','248,44','248,44'],['1','262,48','262,08','249,74'],['2','282,69','281,22','254,00'],['3','305,84','302,00','262,72'],['4','323,27','313,59','277,13'],['5','326,42','298,90','298,90']],29)
sub('När valfriheten blir värdefull')
para('Vid k = 1 är det värt 0,40 poäng att få avstå arvet. Vid k = 5 är motsvarande värde 27,52. En perfekt stege är bra för nästa stegförsök men ofta värdelös när man behöver fem lika.')
para('Den som tvingas ärva alla fem får 14,69 poäng mindre än den som måste välja fyra. Den femte tärningen tar då bort möjligheten att få ett nytt utfall gratis. Vid frivilligt arv kan spelaren alltid imitera en snävare regel.')
sub('Vad måste sparas i Bellmans tillstånd?')
para('I klassiskt spel försvinner handen när raden skrivits. Här beror nästa hand på den gamla. För varje laglig rad måste spelaren värdera både poängen och nästa startsituation. Vid slumpmässigt arv tas medelvärdet efter radvalet. Vid frivilligt arv väljs den bästa delmängden.')
eq('Värde av att få välja två i stället för att lotta två    +28,69 poäng')
para('I experimentet prövades även oberoende överföring av varje tärning med sannolikhet p. När p = 1 får alla samma regel som vid obligatoriskt arv av fem.')
page('06    /    FÖNSTER','Det elaka protokollet')
para('Spelaren väljer bland de N första lediga raderna. Varje bokförd rad släpper fram en ny. Vid N = 1 bestäms radvalet helt. Vid N = 15 är spelet fritt. Ett större fönster kan alltid imitera ett mindre.',True)
r=list(csv.reader(open('WP18.csv')))[1:]
table([['N','Elakast','Slumpmedel','Standard','Snällast','Universell','Spann']]+[[v[0]]+[fmt(v[j]) for j in [1,3,6,5,7,8]] for v in r],19)
para('Alla ordningar täcks vid N ≥ 9. Vid N = 1 är ordningen irrelevant. För N = 2–8 kommer medel från 512 slumpningar och ytterligheterna från en utökad sökning. Spannen är där undre gränser. Vid N = 3 förklarar skillnaden i bonusbidrag 26,13 av 28,73 poäng.')
sub('En och samma ordning för hela familjen')
para('Par, Chans, liten stege, ettor, stor stege, tvåor, två par, treor, fyrtal, fyror, kåk, tretal, femmor, sexor, Yatzy.',True)
para('Av 1 022 fulltestade ordningar maximerade denna den lägsta relativa elakheten över N = 2–14. Den når minst 82,2 % av vägen från snällast till elakast funnen. Ett gemensamt exakt minimum är omöjligt. N = 13 kräver kåk sist före Yatzy. N = 12 kräver femmor på den platsen.')
page('07    /    DUELL','En Bellman med två protokoll')
para('Vi turas om att spela hela turer. A börjar, B avslutar. Båda ser båda protokollen. En seger ger en matchpoäng, oavgjort en halv och förlust noll. Båda försöker maximera sin egen förväntade matchpoäng.',True)
sub('Vad behöver du veta?')
para('Låt x = (M, b) vara den aktive spelarens öppna rader och övre delsumma kapad vid 63. Låt y vara motståndarens motsvarighet. Ledningen d är skillnaden mellan redan bokförda totaler, inklusive eventuell utbetald bonus. Separata totaler är överflödiga när d är känt.')
para('W(x, y, d) är den aktiva spelarens förväntade matchpoäng före ett nytt kast. Vid en färdig hand h ger rad j en ökning g som även inkluderar en eventuell ny bonus. Spelarna byter plats och ledningen byter tecken.')
eq('F0(h) = max över tillåtna j av [1 − W(y, x’, −d − g)]')
para('För omslag väljs delmängden med högst förväntat värde efter nästa kast. Före turen tar vi medel över första handen. När båda är klara betalar W ett om d är positivt, en halv vid noll och annars noll. Varje tur minskar antalet tomma rader. Därför räcker baklängesräkning.')
sub('Varför ser sista spelaren ut att ha en fördel?')
para('Med identiska protokoll och lika poäng kan en spelare som agerar sist ignorera sin extra information. I ett enskilt sista varv kan B imitera A:s fördelning av poäng och därmed garantera minst en halv matchpoäng. B kan ibland vinna mer genom att reagera på A:s utfall.')
para('I vårt femradersfall med fyrtal, stor stege, kåk, Chans och Yatzy fick A 48,94 % och B 51,06 % när båda spelade optimalt. Skillnaden mellan spelarna är 2,12 procentenheter. Fördelen jämfört med en neutral start är 1,06.')
sub('Finns en given omgång för strategibytet?')
para('Den fullt informerade spelaren kan optimera för seger från första slaget. Frågan för en människa är hur mycket det kostar att vänta. Det är ett mätbart pris, och nästa sida visar hur det varierar med ställningen.')
page('07    /    DUELL','Vad kostar det att vänta?')
para('Vi börjar när båda har fem rader kvar, alltså inför omgång 11. Överdelen är avslutad. Båda har samma fem lediga rader. Vi prövar alla 126 sätt att välja fem av underdelens nio rader och ger varje kombination samma vikt.',True)
para('A kastar först. B spelar hela tiden optimalt för matchen och känner A:s regel. A maximerar egen poäng tills k egna rader återstår och spelar därefter optimalt för matchen. Vid k = 0 byter A aldrig. Varje kolumn anger förväntad matchpoäng i procent.')
table([['Byte med k kvar','20 efter','Lika','20 före','Tapp vid lika, pp'],['0  Aldrig','18,47','46,47','76,28','2,30'],['1  Omgång 15','18,83','47,00','76,65','1,77'],['2  Omgång 14','19,64','47,75','77,10','1,02'],['3  Omgång 13','20,30','48,26','77,38','0,51'],['4  Omgång 12','20,60','48,58','77,57','0,19'],['5  Omgång 11','20,74','48,77','77,68','0,00']],26)
sub('När en halv procentenhet spelar roll')
para('Vid lika poäng ger ett byte med fyra rader kvar ett tapp under 0,50 procentenheter i 112 av 126 situationer. Med tre rader kvar klarar 82 av 126 samma krav. Sämsta tapp stiger från 1,34 till 2,99 procentenheter.')
para('Störst förlust vid lika poäng och uteblivet byte uppstår med par, tretal, liten stege, Chans och Yatzy. Då ökar A:s matchvärde från 42,22 till 48,59 % med fullt matchspel. Underläge och ledning får också olika effekt. Med 20 poängs underläge är snittkostnaden för att aldrig byta 2,27 procentenheter, med 20 i ledning 1,41.')
sub('Vad kan vi säga om ett helt parti?')
para('Det här är ett kontrollerat slutspelsförsök. Vid ett riktigt bord har spelarna ofta olika rader kvar och en osäker bonus. Tabellen mäter inte hur ofta dessa lägen uppstår. Den kan heller inte mäta kostnaden för att spela poängstrategi under de första tio omgångarna.')
eq('Praktisk startregel i testlägena    Börja tänka match med fyra rader kvar.')
page('07    /    DUELL','Två treor och en hemlighet')
para('Det står lika. Du spelar först i sista omgången och har bara Chans kvar. Efter andra slaget har du 3 3 4 5 6. Din motståndare har en hel tur kvar. Båda har avslutat överdelen.',True)
sub('Samma totalpoäng, olika svar')
table([['Din åtgärd','B har stor stege','B har Chans','Hälften vardera'],['Ta 21 direkt','100,00 %','19,96 %','59,98 %'],['Behåll 4 5 6','95,63 %','33,67 %','64,65 %']],29)
para('Med stor stege kan B högst ta 20. Då vinner 21 säkert. Om B har Chans och får se ditt resultat kan B välja hur mycket risk som behövs. Att slå om treorna höjer ditt matchvärde med 13,71 procentenheter i det fallet.')
sub('Vad är det värt att få titta?')
para('Anta att sannolikheten för stor stege är p och att B känner sitt mål när det är dags att kasta. Bland alla sätt att spara återstår två konkurrerande alternativ. De ger följande förväntade matchpoäng.')
eq('Stanna    0,19961 + 0,80039 p                 Slå om    0,33668 + 0,61958 p')
para('Kurvorna korsas vid ungefär 75,8 %. Är du mer säker än så på att B har stor stege ska du stanna. Med lika sannolika rader väljer du omslag. Om du får se raden väljer du rätt i båda fallen och når 66,83 % i stället för 64,65 %. Det är värt 2,19 procentenheter före avrundning.')
sub('En löpande summa avslöjar mer än man tror')
para('Med direkt bonusbokföring avslöjar ett hopp på exakt 50 en Yatzy. Ett hopp på 20 kan vara stor stege, fyrtal eller Chans. En följd av ökningar ändrar vilka protokoll som är möjliga. Två personer med samma summa kan därför ge olika prognos om du minns vägen dit.')
para('Mot en känd strategi kan du uppdatera en sannolikhetsfördelning över dolda protokoll efter varje observation. Om båda döljer sina rader och väljer strategiskt kan dragen själva signalera information. Då behöver vi specificera vad som är offentligt och hur spelarna drar slutsatser om varandra.')
page('08    /    METOD','Så granskar du resultaten')
sub('Tvåspelarkoden')
para('match.cpp räknar fem återstående rader för båda, med alla 121 startdifferenser från −60 till +60. all.cpp upprepar beräkningen för alla 126 gemensamma femradersmängder och tre startdifferenser. Skillnaden i redan bokförd poäng är ett ingångsvärde. Båda kan sedan få olika rader kvar.')
para('För en tur enligt singelstrategin beräknas fördelningen över rad och poäng genom att föra sannolikhetsmassa genom beslutsträdet. För matchstrategin väljs högsta matchvärde direkt. Vid lika singelvärden används kodens fasta ordning. Val mellan likvärdiga poängdrag kan påverka matchresultatet.')
para('Kontrollerna omfattar normaliserade väntevärden, monotonicitet i ledning och överensstämmelse mellan de två körningarna för den gemensamma testmängden. När båda använder samma poängstrategi med identiskt startläge blir värdet 50 %. hidden.py prövar alla sparalternativ och räknar motståndarens optimala svar på varje möjlig slutsumma.')
sub('Underlag från singelstudierna')
para('Kapitel 1–3 bygger på projektets Bellmantabell, simuleringen med 19 regler, de evolutionära regelserierna, heltalstrappan, den beräknade fördelningen för slutpoäng samt Genie-experimentets miljon parade partier. Extremexemplen finns som separata protokoll i kodpaketet.')
para('Kapitel 4–6 sammanfattar rekordjakten, WP13 om kastbudget, WP15–16 om ärvda tärningar och WP17–18 om fönster och ordning. WYT-avsnittet återger vårt tidigare räkneexempel med modellantaganden. Det totala tävlingsunderlaget är inte fastställt.')
sub('Nästa experiment')
para('Sampla riktiga protokollpar efter 5, 8, 10 och 12 omgångar. Låt poängstrategin möta en vinststrategi på samma startlägen. Registrera vilka tärningar som behålls, radval och ändrat matchvärde. Jämför därefter synligt protokoll, synlig poänghistorik och enbart ett ögonblicksfoto av poängställningen.')
para('Denna första utgåva samlar huvudresultaten. Hela tvåspelarspelet från tomma protokoll och jämvikt med ömsesidigt dold information är öppna frågor.',True)
close();c.save()
