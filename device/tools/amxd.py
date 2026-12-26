#!/usr/bin/env python3
"""Unpack and repack the frozen Clonk device (.amxd).

  amxd.py list   <device.amxd>
  amxd.py unpack <device.amxd> <folder>            patch as Clonk.json, scripts as *.js, licences, binaries
  amxd.py pack   <device.amxd> <folder> <new.amxd> same container with the patch and scripts from <folder>

"pack" replaces Clonk.json and the *.js files that exist in <folder>; everything else (audio engine,
licence texts) is copied byte for byte from the first device.

Container: 32-byte "ampf" header, then "mx@c" (offset of the directory), the file contents, and the
directory "dlst" with one "dire" record per file (type, fnam, sz32, of32, vers, flag, mdat).
"""
import json
import struct
import sys
from pathlib import Path


def read(path):
    data = Path(path).read_bytes()
    if data[:4] != b"ampf" or data[32:36] != b"mx@c":
        sys.exit(f"{path}: not a frozen .amxd")
    body = data[32:]
    directory = struct.unpack(">I", body[12:16])[0]
    if body[directory:directory + 4] != b"dlst":
        sys.exit(f"{path}: directory not found")
    end = directory + struct.unpack(">I", body[directory + 4:directory + 8])[0]
    pos, files = directory + 8, []
    while pos < end:
        size = struct.unpack(">I", body[pos + 4:pos + 8])[0]
        fields, p = [], pos + 8
        while p < pos + size:
            n = struct.unpack(">I", body[p + 4:p + 8])[0]
            fields.append((body[p:p + 4], body[p + 8:p + n]))
            p += n
        f = dict(fields)
        name = f[b"fnam"].split(b"\0")[0].decode()
        offset, length = (struct.unpack(">I", f[k])[0] for k in (b"of32", b"sz32"))
        files.append((name, fields, body[offset:offset + length]))
        pos += size
    return data[:32], files


def write(path, header, files):
    contents, directory = b"", b""
    for _, fields, content in files:
        record = b""
        for key, value in fields:
            if key == b"of32":
                value = struct.pack(">I", 16 + len(contents))
            elif key == b"sz32":
                value = struct.pack(">I", len(content))
            record += key + struct.pack(">I", len(value) + 8) + value
        directory += b"dire" + struct.pack(">I", len(record) + 8) + record
        contents += content
    body = (b"mx@c" + struct.pack(">III", 16, 0, 16 + len(contents)) + contents
            + b"dlst" + struct.pack(">I", len(directory) + 8) + directory)
    Path(path).write_bytes(header[:28] + struct.pack("<I", len(body)) + body)


def main(a):
    if len(a) == 2 and a[0] == "list":
        for name, _, content in read(a[1])[1]:
            print(f"{len(content):>9}  {name}")
    elif len(a) == 3 and a[0] == "unpack":
        out = Path(a[2])
        for i, (name, _, content) in enumerate(read(a[1])[1]):
            target = out / ("Clonk.json" if i == 0 else name.replace("/", "_"))
            if out.resolve() not in target.resolve().parents:
                sys.exit(f"unsafe file name: {name}")
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(content.rstrip(b"\0") if i == 0 else content)
    elif len(a) == 4 and a[0] == "pack":
        header, files = read(a[1])
        src, new = Path(a[2]), []
        for i, (name, fields, content) in enumerate(files):
            if i == 0:
                content = (src / "Clonk.json").read_bytes().rstrip(b"\0")
                json.loads(content)
                content += b"\0"
            elif name.endswith(".js") and (src / name).exists():
                content = (src / name).read_bytes()
            new.append((name, fields, content))
        write(a[3], header, new)
    else:
        sys.exit(__doc__)


main(sys.argv[1:])
