set -eu
d=dfold$1;mkdir -p $d;python fold.py "$1" >$d/chip.sv;cp dpack$1/weights.hex "$d/"
(cd $d;python ../cec.py >proof 2>&1;sed -n '/6. Printing statistics/,$p' proof >summary;grep 'Networks are equivalent' summary)
