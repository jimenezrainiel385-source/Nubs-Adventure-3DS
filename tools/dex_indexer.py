#!/usr/bin/env python3
"""Index class/member metadata from a Dalvik DEX without third-party packages.

Usage:
  python dex_indexer.py classes.dex --json dex-index.json

This parses DEX identifier tables and class_data_item structures. It does NOT
disassemble or decompile method bodies.
"""
import argparse
import json
import struct
from pathlib import Path


class Dex:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        self.size = len(self.data)

    def u16(self, off):
        return struct.unpack_from("<H", self.data, off)[0]

    def u32(self, off):
        return struct.unpack_from("<I", self.data, off)[0]

    def uleb(self, off):
        value = shift = 0
        while True:
            byte = self.data[off]
            off += 1
            value |= (byte & 0x7F) << shift
            if byte < 0x80:
                return value, off
            shift += 7
            if shift > 35:
                raise ValueError("Invalid ULEB128")

    def read_strings(self, count, offset):
        result = []
        for i in range(count):
            pos = self.u32(offset + 4 * i)
            _, pos = self.uleb(pos)  # UTF-16 length; decode bytes to NUL.
            end = self.data.index(0, pos)
            result.append(self.data[pos:end].decode("utf-8", "replace"))
        return result

    def parse(self):
        if self.data[:4] != b"dex\n":
            raise ValueError("Input is not a DEX file")
        h = {name: self.u32(off) for name, off in {
            "strings": (56, 60), "types": (64, 68),
            "protos": (72, 76), "fields": (80, 84),
            "methods": (88, 92), "classes": (96, 100),
        }.items()}
        strings = self.read_strings(*h["strings"])
        types = [strings[self.u32(h["types"][1] + 4*i)]
                 for i in range(h["types"][0])]
        protos = []
        for i in range(h["protos"][0]):
            off = h["protos"][1] + 12*i
            ret = types[self.u32(off + 4)]
            params_off = self.u32(off + 8)
            params = []
            if params_off:
                count = self.u32(params_off)
                params = [types[self.u16(params_off + 4 + 2*j)]
                          for j in range(count)]
            protos.append("(" + "".join(params) + ")" + ret)
        fields = []
        for i in range(h["fields"][0]):
            off = h["fields"][1] + 8*i
            fields.append({
                "class": types[self.u16(off)],
                "type": types[self.u16(off + 2)],
                "name": strings[self.u32(off + 4)],
            })
        methods = []
        for i in range(h["methods"][0]):
            off = h["methods"][1] + 8*i
            methods.append({
                "class": types[self.u16(off)],
                "prototype": protos[self.u16(off + 2)],
                "name": strings[self.u32(off + 4)],
            })

        classes = []
        for i in range(h["classes"][0]):
            off = h["classes"][1] + 32*i
            class_idx = self.u32(off)
            super_idx = self.u32(off + 8)
            data_off = self.u32(off + 24)
            item = {
                "class": types[class_idx],
                "super": "" if super_idx == 0xFFFFFFFF else types[super_idx],
                "fields": [],
                "methods": [],
            }
            if data_off:
                pos = data_off
                counts = []
                for _ in range(4):
                    value, pos = self.uleb(pos)
                    counts.append(value)
                static_fields, instance_fields, direct_methods, virtual_methods = counts
                for count in (static_fields, instance_fields):
                    idx = 0
                    for _ in range(count):
                        diff, pos = self.uleb(pos)
                        idx += diff
                        access, pos = self.uleb(pos)
                        f = fields[idx]
                        item["fields"].append({**f, "access": access})
                for count in (direct_methods, virtual_methods):
                    idx = 0
                    for _ in range(count):
                        diff, pos = self.uleb(pos)
                        idx += diff
                        access, pos = self.uleb(pos)
                        code_off, pos = self.uleb(pos)
                        m = methods[idx]
                        item["methods"].append({**m, "access": access,
                                                "code_off": code_off})
            classes.append(item)
        return {
            "dex_version": self.data[4:7].decode("ascii", "replace"),
            "file_size": self.size,
            "counts": {
                "strings": len(strings), "types": len(types),
                "prototypes": len(protos), "fields": len(fields),
                "methods": len(methods), "classes": len(classes),
            },
            "classes": classes,
        }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dex")
    parser.add_argument("--json", dest="output")
    args = parser.parse_args()
    result = Dex(args.dex).parse()
    rendered = json.dumps(result, indent=2)
    if args.output:
        Path(args.output).write_text(rendered, encoding="utf-8")
    print(json.dumps(result["counts"], indent=2))


if __name__ == "__main__":
    main()
