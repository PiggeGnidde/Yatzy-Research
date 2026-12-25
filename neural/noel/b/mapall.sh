set -eu
for t in 1 5 1666;do (bash map.sh 4200839x$t >map$t && bash test.sh 4200839x$t $t) &done
wait
