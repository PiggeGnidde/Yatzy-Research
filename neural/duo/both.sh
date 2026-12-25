set -eu
python both.py
sed 's/final.py/bothmap.py/' final.sh >m55.sh
sed 's/tverify.cpp/tverify55.cpp/' testt.sh >v55.sh
for a in fit55 teval55 texact55 diagnose55;do bash build $a & done;wait
for a in base a4 c16;do
 OMP_NUM_THREADS=4 ./fit55 $a 10000 >bia$a
 echo "$(cat $a) $(cut -d' ' -f2- bia$a)" >j$a
 bash m55.sh j$a &
done
OMP_NUM_THREADS=3 ./teval55 3500 590000 jbase ja4 jc16 >both.screen
wait
