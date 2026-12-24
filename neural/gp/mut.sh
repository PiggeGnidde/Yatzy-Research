set -e
bash build mutate
./mutate tree.gp r28.dat spruce.gp 450 2>spruce.log &
./mutate pure.gp zero.dat free.gp 1600 2>free.log &
./mutate med.gp b3.dat slim.gp 900 2>slim.log &
wait
