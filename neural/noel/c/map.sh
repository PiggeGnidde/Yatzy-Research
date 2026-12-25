set -eu
mkdir -p d$1
python emit.py $1 >d$1/chip.sv
cd d$1
python ../cec.py >proof 2>&1
sed -n '/6. Printing statistics/,$p' proof >summary
grep -E 'NAND|DFF|NOT|equivalent' summary
