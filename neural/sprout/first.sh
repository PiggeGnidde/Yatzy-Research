set -eu
bash build first
for x in g64-16p g64-8p z64-2p z32-2p;do (./first $x ${x}f 0.15 2>log${x}f;bash map.sh ${x}f)& done
wait
