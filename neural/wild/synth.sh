set -eu
mkdir -p $1
python make.py $2 $3 $4 >$1/chip.sv
cd $1;python ../whole.py opt >area.log 2>&1
sed -n '/6. Printing statistics/,$p' area.log >area.txt
