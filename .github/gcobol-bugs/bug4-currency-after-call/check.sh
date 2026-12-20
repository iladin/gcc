#!/bin/bash
# iladin/gcc issue: after any CALL, a floating-currency edited item prints
# $$$,$$$,$$0.00 instead of $60.00 (gcobol 16 regression).
set -u
gcobol -o currency currency-main.cbl currency-sub.cbl || { echo "BUG: compile failed"; exit 1; }
out=$(./currency)
echo "$out"
expected=$'before call [        $60.00]\nafter call  [        $60.00]'
if [ "$out" != "$expected" ]; then
  echo "BUG: expected:"
  echo "$expected"
  exit 1
fi
