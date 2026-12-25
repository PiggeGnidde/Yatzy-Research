set -eu
d=dt$1
mkdir -p $d
python countmap.py $1 >$d/chip.sv
cd $d
python ../cec.py >proof 2>&1
sed -n '/6. Printing statistics/,$p' proof >summary
grep 'Networks are equivalent' summary
