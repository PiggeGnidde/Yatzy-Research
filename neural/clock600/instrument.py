from pathlib import Path
src=Path('df2/chip.sv').read_text()
s=src.replace('input clk,rst,start,','input clk,rst,start,input inject,input [10:0] supplied,').replace('end else if(i==83)begin','end else if(i==83&&inner&&slot==0&&inject)begin peak<=supplied;slot<=14;i<=84;end else if(i==83)begin')
Path('dsim').mkdir(exist_ok=True)
Path('dsim/chip.sv').write_text(s)
