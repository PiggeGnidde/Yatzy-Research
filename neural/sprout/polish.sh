set -eu
bash build polish
for x in g64-16 g64-8 z64-2 z32-2 g32-16;do (./polish $x ${x}p 0.4 2>log${x}p;bash map.sh ${x}p)& done
wait
