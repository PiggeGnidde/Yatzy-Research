set -eu
python validate.py
verilator-cli --cc --exe --build -j 2 -Wno-fatal --top-module both --Mdir ob both.sv enc.cpp >ebuild 2>&1
ob/Vboth >encoder.log
