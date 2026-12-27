#!/bin/bash
set -eu
cd "$(dirname "$0")"
for spec in ../ice:10 .:5; do
 (cd "${spec%:*}"
 bash run.sh
 bash check.sh test chip.sv "${spec#*:}"
 )
done
for seed in 2 3;do
 yowasp-nextpnr-ice40 --hx8k --package ct256 --json chip.json --freq 25 --seed "$seed" --pcf-allow-unconstrained >route$seed.log 2>&1
done
bash check.sh ref ../dbit/chip.sv 147
test "$(wc -l <ref/test)" = 18
diff ref/test ../ice/test/test
diff ref/test test/test
diff ref/test original.tsv
bash more.sh
test "$(wc -l <test/extra)" = 24
diff test/extra mixed.tsv
grep -E 'ICESTORM_LC:|Max frequency' route*.log
