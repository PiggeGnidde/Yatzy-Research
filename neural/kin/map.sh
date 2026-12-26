set -eu
mkdir -p d$1
python gen.py "$@"
cd d$1
python ../cec.py >proof 2>&1
sed -n '/6. Printing statistics/,$p' proof >summary
grep 'Networks are equivalent' summary
