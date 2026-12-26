set -eu
mkdir -p d$1
python gen.py "$1" >d$1/chip.sv
cd d$1
python ../cec.py >proof 2>&1
sed -n '/6. Printing statistics/,$p' proof >summary
if ! grep 'Networks are equivalent' summary;then
 python ../fix.py >>summary 2>&1;grep 'Networks are equivalent' summary
fi

