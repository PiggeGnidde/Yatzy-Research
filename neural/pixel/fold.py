import sys
from pathlib import Path
s=Path('dpack'+sys.argv[1]+'/chip.sv').read_text()
s=s.replace('reg signed [23:0] mac,outsum;', 'wire signed [23:0] mac={z,h};reg [3:0] upperbits;wire signed [23:0] outsum={upperbits,sum};').replace('mac<=','{z,h}<=').replace('outsum<=','{upperbits,sum}<=')
s=s.replace('reg [5:0] srcid,dst;', 'wire [5:0] srcid=j;reg [5:0] dst;').replace('srcid<=','j<=')
s=s.replace('reg [3:0] digit;', 'wire [3:0] digit={k[1:0],bitpos};').replace('digit<=','{k[1:0],bitpos}<=')
print(s)
