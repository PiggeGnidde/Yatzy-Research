set -eu
d=dpack$1;mkdir -p $d;python rotate.py "$1" >$d/chip.sv;cp dmr32_16_8/weights.hex "$d/"
(cd $d;python ../cec.py >proof 2>&1;sed -n '/6. Printing statistics/,$p' proof >summary;grep 'Networks are equivalent' summary)
