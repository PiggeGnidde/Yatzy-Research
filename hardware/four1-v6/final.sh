set -eu
d=$PWD
python vectors.py | (cd "$1"; "$d/release" "$d" 0) >vectors.txt
bash quick.sh
verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module top --Mdir allobj core.sv terminal.sv plus.sv check.cpp >all.log 2>&1
awk 'NR==1||NR==4||NR==8||NR==12||NR==48||NR==22||NR==23||NR==24||NR>=249' vectors.txt | split -n r/4 - batch-
for f in batch-*; do allobj/Vtop <"$f" >"summary-$f" & done
wait
cat summary-batch-* >all.txt
! grep FAIL all.txt && test "$(grep -c PASS all.txt)" = 4
