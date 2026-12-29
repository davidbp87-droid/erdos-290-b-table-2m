#!/bin/sh
# Compute b(a) for a=1..A (default 2000000) in resumable chunks of 100000.
# Existing complete chunk files are kept; delete chunks/ to recompute.
set -eu
cd "$(dirname "$0")"
A=${1:-2000000}
CH=100000
mkdir -p chunks
[ -x ./padic290 ] || g++ -O2 -o padic290 padic290.cpp
start=1
while [ "$start" -le "$A" ]; do
  end=$((start + CH - 1)); [ "$end" -gt "$A" ] && end=$A
  f=$(printf 'chunks/b_%07d_%07d.txt' "$start" "$end")
  want=$((end - start + 1))
  if [ -f "$f" ] && [ "$(wc -l < "$f")" -eq "$want" ]; then
    echo "skip $f"
  else
    echo "compute $start..$end"
    nice -n 10 ./padic290 "$start" "$end" > "$f.tmp" 2>>compute.log
    mv "$f.tmp" "$f"
  fi
  start=$((end + 1))
done
cat chunks/b_*.txt > b_table.txt
wc -l b_table.txt
sha256sum b_table.txt
