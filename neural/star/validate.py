from pathlib import Path
a=Path('gold.sv').read_text().split('module mask')[0].replace('module encoder','module old_encoder')
b=Path('dcpu/chip.sv').read_text().split('module mask')[0]
s=Path('../ice/enc.py').read_text()
t=s.split('s+=""'+'"')[1].split('"""')[0].replace("slot>=224?8'd224:slot","slot").replace('module both(','module both(input [4:0] step,').replace('encoder B(ab','encoder B(step,ab')
Path('both.sv').write_text(a+b+t)
s=Path('../ice/enc.cpp').read_text().replace('20000','3000').replace('v.index=k;v.eval();','v.index=k;for(int u=0;u<16;u++){v.step=u;v.clk=0;v.eval();v.clk=1;v.eval();}v.step=16;v.clk=0;v.eval();')
Path('enc.cpp').write_text(s)
