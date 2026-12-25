set -eu
cp ../trio/four1/chip.sv original.sv
for n in base round fold foldround bit scan scanbit foldroundbit foldroundhalf3;do
 if ! bash map.sh "$n";then
  (cd d$n;python ../fix.py >>summary 2>&1;grep 'Networks are equivalent' summary)
 fi
done
python area.py >area.txt
for k in {0..11};do python narrow.py bit$k;done >rom.log
for k in {0..5};do python narrow.py half$k;done >half.log
bash verify.sh foldround 220065
bash verify.sh foldroundbit 314313
python enc.py
verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module both --Mdir ob both.sv enc.cpp >ebuild 2>&1
ob/Vboth >encoder.log
