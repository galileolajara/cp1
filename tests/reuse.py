"""Compare isolated calls with repeated calls to the embedded CP1 and CM1 parsers."""
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
FIXTURES = ROOT / "tests/reuse"
CC = shlex.split(os.environ.get("CC", "cc"))
SELF_HOSTED = "--self-hosted" in sys.argv


class Reuse(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(tmp.cleanup)
        install = Path(tmp.name) / "bin"
        install.mkdir()
        cls.compiler = install / "cp1-compile"
        cls.driver = install / "driver"
        if SELF_HOSTED:
            compiler = ROOT / "out/cp1-compile"
            parser = ["out/parser2.o", "out/parse2.c.o"]
            cm1 = "out/cm1-new"
        else:
            compiler = ROOT / "bin/cp1-compile"
            parser = ["out/parser.o", "out/parse.c.o"]
            cm1 = "out/cm1"
        shutil.copy2(compiler, cls.compiler)
        subprocess.run([*CC, "-I.", FIXTURES / "driver.c", *parser,
                        f"{cm1}/embed.o", f"{cm1}/parser.o", "out/cm1/vm.o",
                        "-o", cls.driver], cwd=ROOT, check=True)

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.work = Path(tmp.name)
        for name in ("seed.c", "probe.c", "batch.cp1", "nested.cp1"):
            shutil.copy2(FIXTURES / name, self.work)
        (self.work / "tiny.cp1").write_text("// no declarations\n")

    def invoke(self, executable, args, expected=0):
        # A failed parse must give a real diagnostic, not a signal or a timeout.
        result = subprocess.run([executable, *args], cwd=self.work, timeout=60,
                                env=dict(os.environ, PATH="/no-helpers"),
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                text=True)
        self.assertEqual(result.returncode, expected, result.stdout)
        return result.stdout

    def batch(self, sources, label, expected=0):
        # Give every call its own destination so earlier successes can never
        # supply a missing result. Ask for both header and body in turn.
        directory = self.work / label
        directory.mkdir()
        args = []
        results = []
        for i, source in enumerate(sources):
            if str(source).endswith(".cp1"):
                paths = [directory / f"{i}.cp1-{suffix}" for suffix in "bh"]
            else:
                paths = [directory / f"{i}.txt"]
            args.extend([source, paths[i % len(paths)]])
            results.append(paths)
        log = self.invoke(self.driver, args, expected)
        return results, log

    def check_fresh(self, sequence):
        # Give each baseline its own process. Report the first differing byte
        # instead of printing an entire binary cache on failure.
        baseline = {}
        for i, source in enumerate(dict.fromkeys(sequence)):
            files, _ = self.batch([source], f"fresh-{i}")
            baseline[source] = [p.read_bytes() for p in files[0]]
        files, _ = self.batch(sequence, "reused")
        for i, source in enumerate(sequence):
            for path, expected in zip(files[i], baseline[source]):
                with self.subTest(call=i + 1, source=str(source), output=path.name):
                    actual = path.read_bytes()
                    self.assertEqual(len(actual), len(expected))
                    if actual != expected:
                        offset = next(j for j, b in enumerate(actual) if b != expected[j])
                        self.fail(f"byte {offset}: got {actual[offset]}, expected {expected[offset]}")

    def test_parser_corpus(self):
        # Covers declarations, imports, aliases, nested scopes, strings,
        # templates and the large allocations in the compiler itself.
        sources = sorted((ROOT / "Cp1").glob("*.cp1"))
        self.assertTrue(sources)
        sources += [ROOT / "tests/meta.cp1", "tiny.cp1", "nested.cp1"]
        self.check_fresh(sources + sources[::-1])

    def test_cm1_globals_macros_definitions_and_bindings(self):
        cases = ["seed.c", "probe.c", "probe.c", "seed.c"] * 40
        outputs, _ = self.batch(cases, "alternating")
        for i, (source, paths) in enumerate(zip(cases, outputs)):
            with self.subTest(call=i + 1, source=source):
                expected = b"first\n" if source == "seed.c" else b"second"
                self.assertEqual(paths[0].read_bytes(), expected)

    def test_reflection_flag_stays_on_its_own_template(self):
        # These files differ only in one JS template's @reflection option.
        # Even in the same source file the next native template must not
        # inherit that bit from a reused Lemon stack slot.
        source = """meta #lead {
   result-a()
}
meta #mirror @js @reflection {
   result-b()
}
meta #native {
   result-c()
}
meta #other @no-cache {
   result-d()
}
"""
        (self.work / "on.cp1").write_text(source)
        (self.work / "off.cp1").write_text(source.replace(" @reflection", ""))
        (on, off), _ = self.batch(["on.cp1", "off.cp1"], "flags")
        for a, b in zip(on, off):
            with self.subTest(cache=a.name):
                x, y = a.read_bytes(), b.read_bytes()
                self.assertEqual(len(x), len(y))
                self.assertEqual([(u, v) for u, v in zip(x, y) if u != v], [(1, 0)])

    def test_interleaved_large_small_and_native(self):
        self.check_fresh([ROOT / "Cp1/compile.cp1", "seed.c", "tiny.cp1",
                          "probe.c", "nested.cp1", ROOT / "tests/meta.cp1"] * 24)

    def test_parser_returned_error_then_success(self):
        files, log = self.batch(["missing.cp1", "tiny.cp1"], "recover", expected=1)
        self.assertIn("Cannot open file for reading: missing.cp1", log)
        self.assertIn("failed on input 1", log)
        self.assertFalse(any(path.exists() for path in files[0]))
        fresh, _ = self.batch(["tiny.cp1"], "fresh")
        for actual, reference in zip(files[1], fresh[0]):
            self.assertEqual(actual.read_bytes(), reference.read_bytes())

    def check_diagnostic(self, name, source, message):
        (self.work / name).write_text(source)
        _, fresh = self.batch([name], "fresh", expected=1)
        files, reused = self.batch(["nested.cp1", "seed.c", name], "again", expected=1)
        self.assertIn(message, fresh)
        self.assertEqual(reused, fresh)
        self.assertTrue(all(p.exists() for result in files[:-1] for p in result))
        self.assertFalse(any(p.exists() for p in files[-1]))

    def test_parser_error_location(self):
        self.check_diagnostic("bad.cp1", "main()'cint {\n   return +\n}\n",
                              "bad.cp1:2:11: syntax error")

    def test_cm1_does_not_resolve_previous_function(self):
        self.check_diagnostic("bad.c", "int main() {\n   return helper(21);\n}\n",
                              "bad.c:2:11: Function 'helper' not found")

    def compile_and_run(self, source, *args):
        (self.work / "program.c").unlink(missing_ok=True)
        self.invoke(self.compiler, ["-c", "program.c", *args, source])
        subprocess.run([*CC, "program.c", "-o", "program"], cwd=self.work, check=True)
        self.invoke(self.work / "program", [])
        return (self.work / "program.c").read_bytes()

    def test_many_native_templates_and_partial_cache(self):
        # Cross the compiler's initial capacity of 32 instantiations. Check
        # each result separately so a swapped pair cannot pass by summing.
        count = 80
        with (self.work / "batch.cp1").open("a") as f:
            for i in range(count):
                f.write('#emit{\nD("n"#, "%d"#)\n}\n' % i)
            f.write("main()'cint {\n")
            for i in range(count):
                f.write(f"   if result-{i}() != {i} {{ return 1 }}\n")
            f.write("   return 0\n}\n")
        first = self.compile_and_run("batch.cp1")
        results = sorted(self.work.glob("cp1-tmp/*/batch.cp1-emit-*.cp1.cp1"))
        self.assertEqual(len(results), count)
        removed = {p: p.read_bytes() for p in results[::2]}
        for path in removed:
            path.unlink()
        for path in results[1::2]:
            os.utime(path, (1, 1))
        self.assertEqual(self.compile_and_run("batch.cp1"), first)
        for path, data in removed.items():
            self.assertEqual(path.read_bytes(), data)
        for path in results[1::2]:
            self.assertEqual(path.stat().st_mtime, 1, f"unnecessary rerun of {path.name}")

    def test_many_distinct_meta_blocks_in_one_file(self):
        # Each pair deliberately gives helper() a different signature and
        # scratch a different type. Every block must run in a clean CM1 VM.
        pair = (FIXTURES / "pair.cp1.in").read_text()
        count = 24
        with (self.work / "many.cp1").open("w") as f:
            for i in range(count):
                f.write(pair.replace("@N@", str(i)))
            f.write("main()'cint {\n")
            for i in range(count):
                f.write(f"   if set-{i}-ok() != {i} {{ return 1 }}\n")
                f.write(f"   if check-{i}() != {i + 10} {{ return 2 }}\n")
            f.write("   return 0\n}\n")
        first = self.compile_and_run("many.cp1")
        results = list(self.work.glob("cp1-tmp/*/many.cp1-*.cp1.cp1"))
        self.assertEqual(len(results), 2 * count)
        # Mark the results without changing their contents. Leave the parsed
        # source cached and require every @no-cache result to be republished.
        for path in results:
            os.utime(path, (1, 1))
        self.assertEqual(self.compile_and_run("many.cp1"), first)
        for path in results:
            self.assertGreater(path.stat().st_mtime, 1, f"skipped {path.name}")

    def test_late_cm1_error_in_one_file(self):
        # The second block defines helper(). Reference the same generated
        # C name in the third block so only CM1 can catch a stale declaration.
        pair = (FIXTURES / "pair.cp1.in").read_text().replace("@N@", "1")
        (self.work / "late-error.cp1").write_text(pair + """meta #bad {
#  "_Fhelper_0();"
}
#bad{}
main()'cint { return 0 }
""")
        log = self.invoke(self.compiler, ["-c", "program.c", "late-error.cp1"], expected=1)
        self.assertIn("Function '_Fhelper_0' not found", log)
        self.assertFalse((self.work / "program.c").exists())
        outputs = list(self.work.glob("cp1-tmp/*/late-error.cp1-*.cp1.cp1"))
        self.assertEqual(len(outputs), 2)
        self.assertFalse(any("-bad-" in p.name for p in outputs))

    def test_nested_native_restores_outer_compiler(self):
        # An inner template executes while compiling the outer template.
        # A second template needs the original -D and a late require needs -I.
        lib = self.work / "lib"
        lib.mkdir()
        (lib / "late.cp1").write_text("late()'cint {\n   return 42\n}\n")
        args = ["nested.cp1", "-Dmode=outer", "-I", "lib", "-g", "deps.d"]
        first = self.compile_and_run(*args)
        self.assertEqual((self.work / "deps.d").read_text(),
                         "program.c: nested.cp1 lib/late.cp1\n")
        self.assertEqual(self.compile_and_run(*args), first)
        self.assertEqual((self.work / "deps.d").read_text(),
                         "program.c: nested.cp1 lib/late.cp1\n")


if __name__ == "__main__":
    if SELF_HOSTED:
        sys.argv.remove("--self-hosted")
    unittest.main(verbosity=2)
