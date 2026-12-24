set -eu
mkdir -p "$1"
python make.py "$2" "$3" 2 >"$1/chip.sv"
(cd "$1";python ../cec.py >proof 2>&1;sed -n '/6. Printing statistics/,$p' proof >summary;grep 'Networks are equivalent' summary)
