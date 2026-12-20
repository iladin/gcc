#!/bin/bash
# iladin/gcc issue: ICE "parser_perform_inline_times: ignoring subscripts" on
# an inline PERFORM whose TIMES count is a subscripted item (GCC 15).
set -u
gcobol -o perform-times perform-times.cob || { echo "BUG: gcobol failed to compile perform-times.cob"; exit 1; }
out=$(./perform-times)
echo "$out"
[ "$out" = $'X\nX' ] || { echo "BUG: expected X printed twice"; exit 1; }

# Each element has a different count, so a wrong subscript offset shows up.
gcobol -o perform-times-varying perform-times-varying.cob || { echo "BUG: gcobol failed to compile perform-times-varying.cob"; exit 1; }
out=$(./perform-times-varying)
echo "$out"
[ "$out" = "12" ] || { echo "BUG: expected 12 (1 + 4 + 7)"; exit 1; }
