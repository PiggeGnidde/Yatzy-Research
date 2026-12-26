set -eu
d=dm$1;mkdir -p $d
(cd $d;ln -sf ../dS dS;python ../serial.py ../$1.txt >chip.sv;unlink dS;python ../cec.py >proof 2>&1;sed -n '/6. Printing statistics/,$p' proof >summary;grep 'Networks are equivalent' summary)
