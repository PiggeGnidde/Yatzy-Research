from pathlib import Path
import shutil
d=Path('dreplay');d.mkdir(exist_ok=True)
s=Path('dz10/chip.sv').read_text()
s=s.replace('reg [9*WIDTH-1:0] ring;',"""reg [91:0] partials;
reg [3:0] lane;
wire [23:0] prior={partials[22],partials[22:0]};""")
s=s.replace('wire [11:0] fromring=ring[8:0]<<3;', 'reg [11:0] fromring;')
s=s.replace("8'hf0,dst[3:0]","8'hf0,lane").replace("3'b100,dst[3:0],srcid[4:0]","3'b100,lane,dst[4:0]")
s=s.replace('stream?8:WEIGHT_BITS-1','stream?8:6').replace('dst<=0;layer<=0;', 'dst<=0;layer<=0;lane<=0;partials<=0;').replace('stream&&dst==HEIGHT-1','stream&&lane==15')
a=s.index(' stream<=0;{upperbits,sum}<=nxt;');b=s.index(' end else if(i==85)',a)
s=s[:a]+""" stream<=0;{upperbits,sum}<=nxt;lane<=lane+1;
 if(lane[1:0]==3)begin layer<=0;dst<=0;{z,h}<=0;partials<=0;end
 else {z,h}<=prior;
 end else if(!layer)begin
 if(srcid==51)begin layer<=1;fromring<={packact,3'b0};{z,h}<=prior;j<=0;end
 else begin
 {z,h}<=nxt;
 if(srcid==14)j<=15+row;
 else if(srcid>=15&&srcid<30)j<=30+cc;
 else if(srcid>=30&&srcid<36)j<=36;
 else j<=srcid+1;
 end
 end else begin
 partials<={nxt[22:0],partials[91:23]};
 if(dst==31)begin tmpact<=act;stream<=1;{z,h}<=outsum;end
 else if(lane[1:0]==3)begin dst<=dst+1;layer<=0;{z,h}<=0;lane[1:0]<=0;end
 else begin lane<=lane+1;{z,h}<={partials[45],partials[45:23]};end
 end end
"""+s[b:]
(d/'chip.sv').write_text(s)
shutil.copyfile('dz10/weights.hex',d/'weights.hex')
