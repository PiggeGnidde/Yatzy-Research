set -eu
bash fastbuild E
bash fastbuild C
./fastC models/r28.bin >ex28
for i in 3 4 6;do ./fastE models/b$i.bin >ex$i;done
bash table.sh
