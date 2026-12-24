set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-8}
for f in game samples sim check explain flip;do bash build "$f";done
./game
./samples
bash train.sh
bash mut.sh
head -c 982 large.gp >one.gp
head -c 991 large.gp >four.gp
python3 pack.py b4.bin one.gp four.gp large.gp tree.gp b6.bin med.gp top.gp spruce.gp slim.gp
./sim 12000 r28.bin b4.bin b6.bin pure.gp sm.gp tree.gp med.gp large.gp middle.gp top.gp
./sim 30000 free.gp
./check 1e-11 tree.gp large.gp med.gp top.gp pure.gp
./check 1e-10 b4.bin one.gp four.gp r28.bin spruce.gp slim.gp
./explain b4.bin one.gp large.gp tree.gp spruce.gp pure.gp
./flip
