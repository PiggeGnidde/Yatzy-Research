set -eu
python counts.py
sed 's/final.py/countmap.py/' final.sh >m45.sh
sed 's/tverify.cpp/tverify45.cpp/' testt.sh >v45.sh
cp fit45.cpp learn45.cpp; bash build learn45
bash build teval45; bash build texact45
for a in base a4 c16 c64;do
 OMP_NUM_THREADS=3 ./learn45 $a 10000 >correct$a
 echo "$(cat $a) $(cut -d' ' -f2- correct$a)" >q$a
 bash m45.sh q$a &
done
OMP_NUM_THREADS=3 ./teval45 3500 590000 qbase qa4 qc16 qc64 >adjust.screen
wait
