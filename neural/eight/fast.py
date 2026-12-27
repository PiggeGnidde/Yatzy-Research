from pathlib import Path
import shutil
d=Path('dfast');d.mkdir(exist_ok=True)
s=Path('dreplay/chip.sv').read_text()
s=s.replace('reg [91:0] partials;', 'reg [45:0] partials;').replace("wire finalbit=digit==(stream?8:6);","""wire binary_in=!layer&&(srcid<36||(srcid>=42&&srcid<=45)||srcid==51);
wire finalbit=binary_in||digit==(stream?8:6);""").replace("wire [23:0] add_nn=","wire [23:0] add_nn=binary_in?(qf[7]?{coef[6:0],7'b0}:0):")
s=s.replace("lane[1:0]==3","lane[0]").replace("lane[1:0]<=0","lane[0]<=0").replace("partials[91:23]","partials[45:23]")
(d/'chip.sv').write_text(s)
shutil.copyfile('dreplay/weights.hex',d/'weights.hex')
