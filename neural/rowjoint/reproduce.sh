set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=6
for x in game play;do bash build "$x";done
./game
if [ "${1:-}" = train ]; then
 for x in rows calibrate joint evolve;do bash build "$x";done
 ./rows >train.bin
 ./calibrate 2 <train.bin >cal2
 python nn.py >nn.log
 for k in 4 6 8;do python qat.py "$k" >q$k.log;done
 ./joint 6500 5 >joint.obs 2>joint.log
 ./evolve <joint.obs >add 2>new.log
 head -20 programs >tmp;cat tmp add >programs
else
 for x in net q4 q6 q8;do base64 -d "$x.b64" >"$x.bin";done
fi
python audit.py >audit.log
function playrow {
 ./play 1e-9 11 16 5 8 "$1"
}
ORACLE=1 playrow 15 >oracle.ev
PERFECT=1 playrow 15 >perfect.ev
NN=1 playrow 15 >nn.ev
NN=1 ANCHOR=1 playrow 15 >anchor.ev
NN=1 ANCHOR=1 playrow 20 >joint.ev
FIXED=1 playrow 15 >fix15.ev
FIXED=1 playrow 20 >final.ev
for k in 4 6 8;do FIXED=1 WEIGHTS=q$k.bin playrow 20 >q$k.ev;done
CAL=2 playrow 15 >cal.ev
GEN=tiny bash map.sh T 15 2
bash mapnet.sh Z 20 net.bin
FIXED=1 bash test.sh Z 20 1 16 5
bash more.sh >dZ/more.log
bash mapnet.sh Q 20 q8.bin
for d in S L;do
 k=8;if [ "$d" = L ];then k=6;fi
 mkdir -p d$d
 python stream.py 20 q$k.bin >d$d/chip.sv
 cp weights.hex d$d/
 (cd d$d;python ../cec.py >proof 2>&1;sed -n '/6. Printing statistics/,$p' proof >summary;grep 'Networks are equivalent' summary)
 FIXED=1 WEIGHTS=q$k.bin bash test.sh "$d" 20 1 16 5
 bash more$d.sh >d$d/more.log
done
bash extra.sh
python area.py >area.txt
python results.py >results.csv
