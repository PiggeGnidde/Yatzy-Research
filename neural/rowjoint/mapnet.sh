set -eu
d=d$1;shift;mkdir -p $d
python chip.py "$@" >$d/chip.sv
cp weights.hex "$d/"
(cd "$d";python ../cec.py >proof 2>&1;sed -n '/6. Printing statistics/,$p' proof >summary;grep 'Networks are equivalent' summary)
