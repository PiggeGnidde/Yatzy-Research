set -eu
# Fast independent arithmetic reference with original combinational encoder.
python - <<'PY'
from pathlib import Path
s=Path('../dbit/chip.sv').read_text()
i=s.index(' reg [2:0] bitpos;')
j=s.index(' wire signed [20:0] other=',i)
s=s[:i]+''' wire signed [20:0] product = $signed(src)*$signed({1'b0,mag});
 wire signed [20:0] rotated=minus?base-product:base+product;
'''+s[j:]
s=s[:s.index(' always @(posedge clk)begin\n carry<=')]+s[s.index(' wire neg=total'):]
s=s.replace('else if(bitpos!=6||digit!=20)acc<=total;else case(layer)','else case(layer)')
Path('gold.sv').write_text(s)
PY
verilator-cli --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir gold gold.sv check.cpp >gold.log 2>&1
for d in gold test;do
 n=1; if [ "$d" = test ];then n=5;fi
 seq 18 41 | xargs -P 3 -I@ $d/Vchip @ $n >$d/raw
 sort -n $d/raw >$d/extra
done
diff gold/extra test/extra
