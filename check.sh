#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
(cd app && GAMES=30 node test.cjs)
(cd wp16 && node test.js)
(cd wp17 && GAMES=30 node test.cjs)
(cd wp18 && GAMES=30 node test.cjs)
(cd wp19 && python3 stats.py)
(cd wp20 && node check.cjs && node ui.cjs)
