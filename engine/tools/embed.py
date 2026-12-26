#!/usr/bin/env python3
"""Writes the resources (PERC.psyn, unmodified, and the factory patches) as a C++ table: embed.py <resources> <out.cpp>"""
import sys, pathlib
root, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
files = sorted((p.relative_to(root).as_posix(), p.read_bytes()) for p in root.rglob("*") if p.is_file())
with open(out, "w") as f:
    f.write('#include "EmbeddedFiles.hpp"\nnamespace percsynth\n{\n')
    for i, (n, d) in enumerate(files):
        f.write(f"alignas(16) static const uint8_t f{i}[] = {{{','.join(map(str, d))}}};\n")
    f.write("static const EmbeddedFile table[] = {\n" + "".join(f'    {{ "{n}", f{i}, {len(d)} }},\n' for i, (n, d) in enumerate(files)) + "};\n")
    f.write(f"const EmbeddedFile* embeddedFiles() {{ return table; }}\nsize_t embeddedFileCount() {{ return {len(files)}; }}\n}} // namespace percsynth\n")
print(len(files), "files")
