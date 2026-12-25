set -eu
for x in g64-16pf g64-8pf z64-2p;do
 (./polish $x ${x}r 2 2>log${x}r;bash map.sh ${x}r)&
done
wait
