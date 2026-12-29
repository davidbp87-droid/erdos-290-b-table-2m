#!/bin/sh
# Second implementation (exact rational, own bigint) over the full range,
# chunked/resumable; compares against b_table.txt at the end.
set -eu
cd "$(dirname "$0")"
A=${1:-2000000}; CH=200000
mkdir -p rat_chunks
[ -x ./rat290 ] || g++ -O2 -o rat290 rat290.cpp
start=1
while [ "$start" -le "$A" ]; do
  end=$((start + CH - 1)); [ "$end" -gt "$A" ] && end=$A
  f=$(printf 'rat_chunks/b_%07d_%07d.txt' "$start" "$end")
  want=$((end - start + 1))
  if [ -f "$f" ] && [ "$(wc -l < "$f")" -eq "$want" ]; then echo "skip $f";
  else echo "rat $start..$end"; nice -n 10 ./rat290 "$start" "$end" > "$f.tmp" 2>>rat.log; mv "$f.tmp" "$f"; fi
  start=$((end + 1))
done
cat rat_chunks/b_*.txt > rat_table.txt
cmp b_table.txt rat_table.txt && echo "FULL SECOND-IMPLEMENTATION MATCH"
sha256sum b_table.txt rat_table.txt
