set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=6
for f in game exact later fresh;do
 bash build "$f"
done
./game
./exact 1e-10 2 >exact.ev
./fresh 65000 m015fff 2 >m015fff.fresh
bash sort.sh
python bounds.py >bounds.log
python proof.py >four.log
for f in f2 r261 r221 bit;do
 if [ "$f" = bit ];then
  (cd dbit;python ../cec.py >proof 2>&1;sed -n '/6. Printing statistics/,$p' proof >summary;python ../fix.py >>summary;grep 'Networks are equivalent' summary)
 else bash mapnew.sh "$f";fi
done
python area.py
python instrument.py
bash verify.sh sim
bash real.sh f2
bash four.sh bit
bash strictcheck.sh
