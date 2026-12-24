#!/bin/sh
# Run from the repository root after building bin/ or out/.
set -eu
compiler=${1:-bin/cp1-compile}
tools=$(dirname "$compiler")
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
# Both compiler builds resolve the parser relative to their install root.
mkdir "$work/bin" "$work/out"
cp "$compiler" "$work/bin/cp1-compile"
cp "$tools/cp1-parse" "$work/bin/"
cp "$tools/cp1-parse" "$work/out/"
if [ "$(basename "$compiler")" = cp1-compile-cm1 ]; then
   cp "$tools/cp1-compile.cm1" "$work/bin/"
fi
cp tests/meta.cp1 "$work/"
cd "$work"
run() {
   PATH=/no-helpers bin/cp1-compile -g deps.d -Dmode=checked -c mixed.c meta.cp1 > log &
   pid=$!
   wait "$pid"
   grep -qx "js four $pid" log
   grep -qx "mixed.c: meta.cp1" deps.d
   "${CC:-cc}" mixed.c -o mixed
   ./mixed
}
run
grep -qx "js three $pid" log
# A cached template should not run again. The other JS invocation opts out.
run
test "$(wc -l < log)" -eq 1
cat > module.cp1 <<'END'
meta #module @js {
#  import * as stdlib from "std"
#  if (!import.meta.main || !stdlib.open) throw Error("module initialization failed")
   main()'cint {
      return 0
   }
}
#module{}
END
PATH=/no-helpers bin/cp1-compile -c module.c module.cp1
test -s module.c

expect_error() {
   if PATH=/no-helpers bin/cp1-compile -c error.c "$1" > log 2>&1; then
      echo "Unexpected success compiling $1" >&2
      exit 1
   fi
   grep -Fq "$2" log
   test ! -f error.c
}
cat > error-js.cp1 <<'END'
meta #broken @js {
#  throw Error("expected JS failure")
}
#broken{}
END
expect_error error-js.cp1 "expected JS failure"

cat > exit-js.cp1 <<'END'
meta #broken @js {
#  std.exit(0)
}
#broken{}
END
expect_error exit-js.cp1 "std.exit(0)"

cat > error-native.cp1 <<'END'
meta #broken {
#  missing-function()
}
#broken{}
END
expect_error error-native.cp1 "missing-function"

cat > error-cm1.cp1 <<'END'
meta #broken {
#  "missing_symbol();"
}
#broken{}
END
expect_error error-cm1.cp1 "missing_symbol"
echo "Embedded meta tests passed"
