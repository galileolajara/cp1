#!/bin/sh
# Run from the repository root after building bin/ or out/.
set -eu
compiler=${1:-bin/cp1-compile}
tools=$(dirname "$compiler")
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
# Only the compiler is installed. No parser or template helpers are on PATH.
mkdir "$work/bin"
cp "$compiler" "$work/bin/cp1-compile"
if [ "$(basename "$compiler")" = cp1-compile-cm1 ]; then
   cp "$tools/cp1-compile.cm1" "$work/bin/"
fi
cp tests/meta.cp1 "$work/"
cd "$work"

# Parse multiple source files, one required body, and one imported header.
# Linking a different implementation checks that the import used the header.
mkdir lib
cat > prog.cp1 <<'END'
require "values.cp1"
import "decl.cp1"
main()'cint {
   return (required() + second() + imported()) - 6
}
END
cat > second.cp1 <<'END'
second()'cint {
   return 2
}
END
cat > lib/values.cp1 <<'END'
required()'cint {
   return 1
}
END
cat > lib/decl.cp1 <<'END'
imported()'cint @real-name(imported) {
   return 111
}
END
echo 'int imported(void) { return 3; }' > imported.c
PATH=/no-helpers bin/cp1-compile -I lib -g prog.d -c prog.c prog.cp1 second.cp1
grep -Fxq "prog.c: prog.cp1 second.cp1 lib/values.cp1 lib/decl.cp1" prog.d
"${CC:-cc}" prog.c imported.c -o prog
./prog
PATH=/no-helpers bin/cp1-compile -I lib -c cached.c prog.cp1 second.cp1
cmp prog.c cached.c

# Both expression lists must grow past 128 entries without wrapping the
# parser's allocation capacity, even though the cache count fits in a byte.
awk -v signature="main()'cint {" 'BEGIN {
   print signature
   printf "   if true"
   for (i = 1; i < 160; i++) printf " && true"
   printf " {\n      return (1"
   for (i = 1; i < 160; i++) printf " + 1"
   print ") - 160\n   }\n   return 1\n}"
}' > long.cp1
PATH=/no-helpers bin/cp1-compile -c long.c long.cp1
"${CC:-cc}" long.c -o long
./long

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
cat > error-parse.cp1 <<'END'
main()'cint {
   return +
}
END
expect_error error-parse.cp1 "error-parse.cp1:2:11: syntax error"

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
echo "Embedded parser and meta tests passed"
