from pathlib import Path

template = Path("Makefile-template").read_text()
for cc in ("clang", "gcc", "tcc"):
    Path("Makefile-" + cc).write_text(template.replace("@cc@", cc))
