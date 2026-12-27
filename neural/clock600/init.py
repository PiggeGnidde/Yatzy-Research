from pathlib import Path
src=Path('elf/dalu1tiny/chip.sv').read_text()
def save(name,s):
 d=Path('d'+name);d.mkdir(exist_ok=True);(d/'chip.sv').write_text(s)
save('flat',src)
s=src.replace('wire [4:0] pos=digit-bitpos;',"""wire [4:0] pos=digit-bitpos;""").replace('mag[bitpos]&&!pos[4] ? src[pos>11?11:pos] : mag[bitpos]&&digit>=16+bitpos&&src[11]', 'mag[bitpos]&&digit>=bitpos&&src[(pos>=11)?11:pos[3:0]]')
s=s.replace('x+1<16','x<15').replace('x+1<88','x<87').replace('x+1<369','x<368').replace('x+1<512','x<511')
save('bit',s)
save('prune',Path('prune/dbest/chip.sv').read_text())
