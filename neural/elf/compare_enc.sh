set -eu
mkdir -p validate
cp ../ice/enc.cpp validate/
cd validate
python - "$1" <<'PY'
from pathlib import Path
import sys
a=Path('../gold.sv').read_text().split('module mask')[0].replace('module encoder','module old_encoder')
b=Path('../d'+sys.argv[1]+'/chip.sv').read_text().split('module mask')[0]
s=Path('../../ice/enc.py').read_text()
t=s.split('s+=""'+'"')[1].split('"""')[0].replace("slot>=224?8'd224:slot","slot")
Path('both.sv').write_text(a+b+t)
PY
verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module both --Mdir ob both.sv enc.cpp >ebuild 2>&1
ob/Vboth >../d$1/encoder.log
