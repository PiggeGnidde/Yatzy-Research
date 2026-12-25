set -eu
d=$1;shift;mkdir -p "$d";echo "$@" >"$d/params"
python combine.py "$@" >"$d/chip.sv"
cd "$d"
python ../cec.py >proof 2>&1
sed -n '/6. Printing statistics/,$p' proof >summary
grep 'Networks are equivalent' summary
