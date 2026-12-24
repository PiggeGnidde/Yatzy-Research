#!/bin/bash
set -eu
python3 compact.py
python3 compact26.py
python3 pack4.py locked frozen p1600 dense24 dense26
bash evbuild net
bash evbuild net2
./evalnet locked.decoded
./evalnet2 frozen.decoded n24 n26 p1600.decoded
