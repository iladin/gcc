#!/bin/bash
# iladin/gcc issue: programs built with gcobol 16 run about twice as slow as
# with gcobol 15 (USAGE DISPLAY arithmetic).
#
# arith.cbl is programs/arith.cbl from github.com/iladin/cobol-bench.
# arithbin.cbl is the same loop on COMP-5 items, which gcobol compiles to
# native arithmetic.  Timing the pair on the same runner gives a ratio that
# does not depend on the machine.  With stock gcobol 16.2 the DISPLAY version
# takes about 14.6x as long as the COMP-5 version; with the fix about 5.7x.
# The check passes below 9x.
set -u
limit=9

gcobol -O2 -o arith arith.cbl       || { echo "BUG: compile failed"; exit 1; }
gcobol -O2 -o arithbin arithbin.cbl || { echo "BUG: compile failed"; exit 1; }

./arith | grep -v '^OTEL' > arith.out
diff arith.out arith.expected || { echo "BUG: wrong arith output"; exit 1; }
./arithbin | grep -v '^OTEL' > arithbin.out
diff arithbin.out arith.expected || { echo "BUG: wrong arithbin output"; exit 1; }

best() {
  local best=""
  for i in 1 2 3; do
    local s e t
    s=$(date +%s%N); "$1" > /dev/null; e=$(date +%s%N)
    t=$(( (e - s) / 1000000 ))
    if [ -z "$best" ] || [ "$t" -lt "$best" ]; then best=$t; fi
  done
  echo "$best"
}

display_ms=$(best ./arith)
binary_ms=$(best ./arithbin)
ratio=$(awk -v d="$display_ms" -v b="$binary_ms" 'BEGIN { printf "%.1f", d / b }')
echo "arith (USAGE DISPLAY): ${display_ms} ms, best of 3"
echo "arithbin (COMP-5):     ${binary_ms} ms, best of 3"
echo "ratio: ${ratio}x (limit ${limit}x)"
if awk -v r="$ratio" -v l="$limit" 'BEGIN { exit !(r < l) }'; then
  exit 0
fi
echo "BUG: USAGE DISPLAY arithmetic is ${ratio}x slower than COMP-5"
exit 1
