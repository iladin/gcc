#!/bin/bash
# iladin/gcc issue: ICE in mh_source_is_literalN on MOVE literal to a binary
# item subordinate to a BASED record (GCC trunk regression).
set -u
status=0

echo "--- gcobol -c based-move.cob"
if gcobol -c based-move.cob -o based-move.o; then
  echo "compiled"
else
  echo "BUG: gcobol failed to compile based-move.cob"
  status=1
fi

echo "--- based-run.cob (MOVE into an ALLOCATEd BASED record)"
if gcobol -o based-run based-run.cob; then
  out=$(./based-run)
  echo "$out"
  if [ "$out" != "BASED OK" ]; then
    echo "BUG: wrong output, expected 'BASED OK'"
    status=1
  fi
else
  echo "BUG: gcobol failed to compile based-run.cob"
  status=1
fi
exit $status
