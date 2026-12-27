#!/bin/bash
set -eu
cd "$(dirname "$0")"
rtl=${1:-../../neural/clock600/ice5/chip.sv}
mkdir -p obj_dir
echo '`timescale 1ns/1ps' >model.sv
cat "$rtl" >>model.sv
"${VERILATOR:-verilator}" --cc --exe --build -j 2 --trace --timescale-override 1ns/1ns -Wno-fatal --top-module chip model.sv bench.cpp >build.log 2>&1 || { tail -30 build.log; exit 1; }
./obj_dir/Vchip
