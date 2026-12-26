set -eu
export FIXED=1 WEIGHTS=r32_16_8.txt DROP=3
cp dfold3/weights.hex weights.hex
for pair in "32767 309" "16285 456" "271 301" "2080 211";do dfold3/obj/Vchip 20 12 16 5 $pair 0 8;done >dfold3/check48.log
