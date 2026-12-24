set -eu
python compilegp.py raw.gp >raw.gp.inc
sed -e '1a #include "raw.gp.inc"' -e 's/int value(int ix){int16_t/int value(int ix){return circuit(bits(pk.ctx.m,pk.ctx.r,ix));int16_t/' gp.h >raw.gp.h
sed "s/gp.h/raw.gp.h/" sim.cpp >rawsim.cpp
bash build rawsim
OMP_NUM_THREADS=3 ./rawsim 5 12 15000 raw.gp >raw.ev
