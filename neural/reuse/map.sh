set -eu
d=d$1;shift;mkdir -p $d
python "${GEN:-hardware}.py" "$@" >$d/chip.sv
cd $d
python ../cec.py >proof 2>&1
sed -n '/6. Printing statistics/,$p' proof >summary
grep 'Networks are equivalent' summary
