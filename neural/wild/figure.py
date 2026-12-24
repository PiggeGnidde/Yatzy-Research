from pathlib import Path
src=Path('q4-77-24').read_text().splitlines()[8]
table=int(src.split()[2])
assert (table>>29)&1 and not (table>>61)&1
p=['''<svg xmlns="http://www.w3.org/2000/svg" width="1060" height="654" viewBox="0 0 1060 654" font-family="system-ui, sans-serif">
<rect width="1060" height="654" rx="18" fill="#101e30"/>
<path stroke="#354860" d="M40 104H1020M525 133V547M40 567H1020"/>''']
def t(x,y,s,n=18,c='#ecf4ff',a='start',w=400):
 p.append(f'<text x="{x}" y="{y}" text-anchor="{a}" font-size="{n}" fill="{c}" font-weight="{w}">{s}</text>')
t(40,40,'YATZY    /    ÖPPNINGSKAST    /    65331',16,'#69dfc7','start',650)
t(40,82,'Så avgör bitfunktion 9 valet mellan 6 och 33',32,w=680)
t(40,145,'Sex bitar bildar en adress',22,w=650)
t(453,181,'6',17,'#ffc075','middle',700);t(495,181,'33',17,'#69dfc7','middle',700)
for i,s in enumerate(['Radbit 3 XNOR treornas bit 1','Ettornas bit 1 XOR två par ledig','Första kastet, förslag till omkast','Femmornas bit 1 XOR chans ledig','Sexornas bit 1','Treornas bit 2 OR sexor ledig']):
 y=218+42*i
 t(40,y,str(5-i),16,'#8da6c3')
 t(68,y,s,17)
 for x,n,c in [(453,61,'#ffc075'),(495,29,'#69dfc7')]:t(x,y,str((n>>(5-i))&1),21,c,'middle',700)
t(40,490,'Spara 6',18,'#ffc075');t(170,490,'111101  →  61  →  0',19,'#ffc075',w=650)
t(40,528,'Spara 33',18,'#69dfc7');t(170,528,'011101  →  29  →  +64',19,'#69dfc7',w=650)
t(555,145,'Den inlärda sanningstabellen',22,w=650)
t(555,179,'Rad = tre höga bitar, kolumn = tre låga',16,'#acc0d9')
for j in range(8):
 t(639+j*46,218,format(j,'03b'),14,'#acc0d9','middle')
 t(585,253+j*39,format(j,'03b'),14,'#acc0d9','middle')
for i in range(64):
 x,y=618+46*(i%8),229+39*(i//8)
 bit=(table>>i)&1
 fill=('#69dfc7' if i==29 else '#ffc075' if i==61 else '#28576a' if bit else '#1c3048')
 p.append(f'<rect x="{x}" y="{y}" width="42" height="35" rx="5" fill="{fill}"/>')
 t(x+21,y+24,str(bit),18,'#101e30' if i in (29,61) else '#e4f9ff' if bit else '#8ca5c3','middle',630)
t(40,604,'Treparet låg 28 steg efter sexan. Funktion 3 och 6 tar ut varandra. Funktion 9 ger 36 stegs ledning.',18,w=540)
t(40,634,'Ett steg är 1/1024 i nätets rangvärde. Bit 0 är den minst signifikanta biten. Tabell 9 i modellen odd.',15,'#adc3dd')
p.append('</svg>')
Path('65331.svg').write_text('\n'.join(p))
