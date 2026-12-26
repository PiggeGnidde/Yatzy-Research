#!/usr/bin/env bash
set -euo pipefail
umask 077
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-9}
base=$1
d=$2
mkdir -p "$d"
awk '$2==0 || $1==0' "$base/grid" >"$d/grid"
for setting in "${@:3}";do
  IFS=_ read -r y cost immediate <<<"$setting"
  export YATZY_CACHE="$d/work.bin"
  echo "$(date +%T) $setting"
  ./policies8 "$y" "$YATZY_CACHE" "$cost" "$immediate" >"$d/value$setting" 2>"$d/log$setting"
  ./lapse7 "$base/cards" <"$d/grid" >"$d/tmp" 2>>"$d/log$setting"
  zstd -q -1 -T3 --rm "$YATZY_CACHE" -o "$d/$setting.zst"
  mv "$d/tmp" "$d/raw$setting"
done
