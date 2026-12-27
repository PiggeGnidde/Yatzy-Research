set -eu
python paired.py >paired.log
for f in thin16 thin32;do python rom.py $f;bash mapnew.sh $f & done
bash dp.sh thin16 thin32
wait
