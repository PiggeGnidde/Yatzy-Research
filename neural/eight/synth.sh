set -eu
for f in book16 book32 book64 control ignore pair;do python rom.py $f;done
for f in book16 book32 book64;do bash mapnew.sh $f & done;wait
for f in control ignore pair;do bash mapnew.sh $f & done;wait
python area.py
