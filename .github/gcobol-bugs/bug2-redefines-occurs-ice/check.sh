#!/bin/bash
# iladin/gcc issue: ICE "symbols_update: data item ... capacity N rejected" on
# a level-01 REDEFINES with OCCURS under -dialect gnu (gcobol 16 regression).
set -u
gcobol -dialect gnu -o ice2 ice2.cob || { echo "BUG: gcobol failed to compile ice2.cob"; exit 1; }
out=$(./ice2 | sed 's/ *$//')
echo "$out"
[ "$out" = "TUESDAY" ] || { echo "BUG: expected TUESDAY"; exit 1; }
