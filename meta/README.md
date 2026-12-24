# Native template compilation

CP1 writes the generated template under `cp1-tmp/` and calls its own compiler
recursively. The generated compiler keeps state in globals, so `nested.h`
saves and clears them for each call. `globals.awk` lists the globals in the
generated C. If a compiler global uses `@real-name`, include its C name in
that list. `alloc.h` tracks allocations made by the inner compiler and
releases them as a group when it returns.

The inner compiler emits temporary C with declarations for the template
functions. `cm1-embed.cp1` calls CM1's reset and parse functions and prepares
the offsets for the VM directly in CM1's buffers. `cm1.c` supplies storage
for globals and binds `O`, `L`, `R`, `D` and `D-is`. Their IDs follow the
order in which the adapter interns their names. The generated CP1 source
is published to the cache after the VM succeeds.

## Bootstrapping

The CM1 compiler is written in CP1 and uses native templates itself.
`embed.cp1.c` and `export.h` are the bootstrap copies generated from
`cm1-embed.cp1` and the linked CM1 sources. The standard Ninja build
regenerates both in `out/cm1-new/` using the bootstrap compiler. If the
adapter changes, update both copies together after testing.

The linked CM1 sources are read-only inputs. The current bootstrap was
generated with CM1 revision `5294e32`. The lexer, parser and intermediate
files are generated in CP1's own `out/` tree. The parser uses CP1's copies
of the shared number encoding and CRC functions.
