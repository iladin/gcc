#!/bin/bash
# iladin/gcc issue: ICE "parser_perform_inline_times: ignoring subscripts" on
# an inline PERFORM whose TIMES count is a subscripted item (GCC 15).
set -u
gcobol -o perform-times perform-times.cob || { echo "BUG: gcobol failed to compile perform-times.cob"; exit 1; }
out=$(./perform-times)
echo "$out"
[ "$out" = $'X\nX' ] || { echo "BUG: expected X printed twice"; exit 1; }
