from pathlib import Path

template = Path("build-template.ninja").read_text().splitlines(keepends=True)
compilers = ("tcc", "clang", "gcc")
for cc in compilers:
    variants = {"": ""}
    if cc != "tcc":
        variants.update({"-debug": " -fsanitize=address -ggdb", "-release": " -O3 -flto"})
    for suffix, flags in variants.items():
        out = []
        for line in template:
            if line.startswith(" command = "):
                command = line.split()[2]
                if command in compilers and command != cc:
                    continue
                if command == cc:
                    line = line.replace("$flags", "$flags" + flags)
            out.append(line.replace("@cc@", cc + flags))
        Path(f"build-{cc}{suffix}.ninja").write_text("".join(out))
