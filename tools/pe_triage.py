#!/usr/bin/env python3
"""Small dependency-free PE triage helper for the local E7 client copies.

It records only structural facts and strings.  It does not execute, patch, or
attach to a target process.  The output is intended to make a static decision
about which module contains the startup boundary before using a GUI debugger.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import struct
from pathlib import Path


IMAGE_DIRECTORY_ENTRY_EXPORT = 0
IMAGE_DIRECTORY_ENTRY_IMPORT = 1
IMAGE_DIRECTORY_ENTRY_BASERELOC = 5
IMAGE_DIRECTORY_ENTRY_TLS = 9
IMAGE_DIRECTORY_ENTRY_DEBUG = 6


def u16(data: bytes, off: int) -> int:
    return struct.unpack_from("<H", data, off)[0]


def u32(data: bytes, off: int) -> int:
    return struct.unpack_from("<I", data, off)[0]


def u64(data: bytes, off: int) -> int:
    return struct.unpack_from("<Q", data, off)[0]


def cstr(data: bytes, off: int) -> str:
    if off < 0 or off >= len(data):
        return ""
    end = data.find(b"\0", off)
    if end < 0:
        end = len(data)
    return data[off:end].decode("utf-8", "replace")


def rva_to_offset(rva: int, sections: list[dict]) -> int | None:
    for section in sections:
        start = section["virtual_address"]
        span = max(section["virtual_size"], section["raw_size"])
        if start <= rva < start + span:
            delta = rva - start
            if delta < section["raw_size"]:
                return section["raw_pointer"] + delta
            return None
    return None


def read_directory(data: bytes, dirs: list[tuple[int, int]], index: int, sections: list[dict]) -> tuple[int, int, int | None]:
    if index >= len(dirs):
        return 0, 0, None
    rva, size = dirs[index]
    return rva, size, rva_to_offset(rva, sections) if rva else None


def extract_strings(data: bytes, minimum: int = 5) -> dict[str, list[str]]:
    ascii_values = sorted({m.group().decode("ascii", "ignore") for m in re.finditer(rb"[ -~]{%d,}" % minimum, data)})
    wide_values = sorted({m.group().decode("utf-16le", "ignore") for m in re.finditer((rb"(?:[ -~]\x00){%d,}" % minimum), data)})
    interesting = re.compile(
        r"(?i)(steam|stove|apimodule|basesdk|initialize|getversion|getuser|gameprofile|ticket|ipc|serverdefault|pcclient|world_asia|live-|epic7|http|https|winhttp|offline|login|auth|error|fail|retry)"
    )
    return {
        "interesting_ascii": [x for x in ascii_values if interesting.search(x)],
        "interesting_utf16": [x for x in wide_values if interesting.search(x)],
    }


def parse_pe(path: Path) -> dict:
    data = path.read_bytes()
    if data[:2] != b"MZ":
        raise ValueError("missing MZ header")
    pe_off = u32(data, 0x3C)
    if data[pe_off:pe_off + 4] != b"PE\0\0":
        raise ValueError("missing PE signature")
    coff = pe_off + 4
    machine = u16(data, coff)
    section_count = u16(data, coff + 2)
    timestamp = u32(data, coff + 4)
    opt_size = u16(data, coff + 16)
    optional = coff + 20
    magic = u16(data, optional)
    is_pe32_plus = magic == 0x20B
    image_base = u64(data, optional + 24) if is_pe32_plus else u32(data, optional + 28)
    entry_rva = u32(data, optional + 16)
    section_alignment = u32(data, optional + 32)
    file_alignment = u32(data, optional + 36)
    image_size = u32(data, optional + 56)
    subsystem = u16(data, optional + 68)
    number_dirs_off = optional + (108 if is_pe32_plus else 92)
    number_dirs = u32(data, number_dirs_off)
    dirs_off = number_dirs_off + 4
    dirs = [(u32(data, dirs_off + i * 8), u32(data, dirs_off + i * 8 + 4)) for i in range(min(number_dirs, 16))]
    section_table = optional + opt_size
    sections: list[dict] = []
    for i in range(section_count):
        off = section_table + i * 40
        name = data[off:off + 8].split(b"\0", 1)[0].decode("ascii", "replace")
        sections.append({
            "name": name,
            "virtual_size": u32(data, off + 8),
            "virtual_address": u32(data, off + 12),
            "raw_size": u32(data, off + 16),
            "raw_pointer": u32(data, off + 20),
            "characteristics": f"0x{u32(data, off + 36):08x}",
            "entropy_hint": round(section_entropy(data, u32(data, off + 20), u32(data, off + 16)), 3),
        })

    exports: list[str] = []
    export_rva, _, export_off = read_directory(data, dirs, IMAGE_DIRECTORY_ENTRY_EXPORT, sections)
    if export_off is not None and export_off + 40 <= len(data):
        ordinal_base = u32(data, export_off + 16)
        num_functions = u32(data, export_off + 20)
        num_names = u32(data, export_off + 24)
        address_of_functions = u32(data, export_off + 28)
        address_of_names = u32(data, export_off + 32)
        address_of_ordinals = u32(data, export_off + 36)
        names_off = rva_to_offset(address_of_names, sections)
        ordinals_off = rva_to_offset(address_of_ordinals, sections)
        functions_off = rva_to_offset(address_of_functions, sections)
        if names_off is not None and ordinals_off is not None and functions_off is not None:
            for i in range(min(num_names, 10000)):
                name_rva = u32(data, names_off + i * 4)
                name_off = rva_to_offset(name_rva, sections)
                if name_off is None:
                    continue
                ordinal = u16(data, ordinals_off + i * 2)
                fn_rva = u32(data, functions_off + ordinal * 4) if ordinal < num_functions else 0
                exports.append(f"{cstr(data, name_off)} @ RVA 0x{fn_rva:x}")

    imports: list[dict] = []
    import_rva, _, import_off = read_directory(data, dirs, IMAGE_DIRECTORY_ENTRY_IMPORT, sections)
    if import_off is not None:
        descriptor_off = import_off
        for _ in range(4096):
            if descriptor_off + 20 > len(data):
                break
            original_first_thunk, _, _, name_rva, first_thunk = struct.unpack_from("<IIIII", data, descriptor_off)
            if not any((original_first_thunk, name_rva, first_thunk)):
                break
            name_off = rva_to_offset(name_rva, sections)
            dll_name = cstr(data, name_off) if name_off is not None else "<invalid>"
            thunk_rva = original_first_thunk or first_thunk
            thunk_off = rva_to_offset(thunk_rva, sections)
            symbols: list[str] = []
            if thunk_off is not None:
                step = 8 if is_pe32_plus else 4
                ordinal_mask = 1 << (63 if is_pe32_plus else 31)
                for j in range(10000):
                    value = u64(data, thunk_off + j * step) if is_pe32_plus else u32(data, thunk_off + j * step)
                    if value == 0:
                        break
                    if value & ordinal_mask:
                        symbols.append(f"ordinal:{value & 0xffff}")
                    else:
                        hint_name_off = rva_to_offset(value, sections)
                        symbols.append(cstr(data, hint_name_off + 2) if hint_name_off is not None else "<invalid>")
            imports.append({"dll": dll_name, "symbols": symbols})
            descriptor_off += 20

    dirs_summary = {
        "export": f"RVA 0x{dirs[IMAGE_DIRECTORY_ENTRY_EXPORT][0]:x}, size {dirs[IMAGE_DIRECTORY_ENTRY_EXPORT][1]}" if len(dirs) > IMAGE_DIRECTORY_ENTRY_EXPORT else None,
        "import": f"RVA 0x{dirs[IMAGE_DIRECTORY_ENTRY_IMPORT][0]:x}, size {dirs[IMAGE_DIRECTORY_ENTRY_IMPORT][1]}" if len(dirs) > IMAGE_DIRECTORY_ENTRY_IMPORT else None,
        "basereloc": f"RVA 0x{dirs[IMAGE_DIRECTORY_ENTRY_BASERELOC][0]:x}, size {dirs[IMAGE_DIRECTORY_ENTRY_BASERELOC][1]}" if len(dirs) > IMAGE_DIRECTORY_ENTRY_BASERELOC else None,
        "tls": f"RVA 0x{dirs[IMAGE_DIRECTORY_ENTRY_TLS][0]:x}, size {dirs[IMAGE_DIRECTORY_ENTRY_TLS][1]}" if len(dirs) > IMAGE_DIRECTORY_ENTRY_TLS else None,
        "debug": f"RVA 0x{dirs[IMAGE_DIRECTORY_ENTRY_DEBUG][0]:x}, size {dirs[IMAGE_DIRECTORY_ENTRY_DEBUG][1]}" if len(dirs) > IMAGE_DIRECTORY_ENTRY_DEBUG else None,
    }
    return {
        "path": str(path),
        "size": len(data),
        "sha256": hashlib.sha256(data).hexdigest(),
        "machine": f"0x{machine:04x}",
        "bits": 64 if is_pe32_plus else 32,
        "timestamp": timestamp,
        "entry_rva": f"0x{entry_rva:x}",
        "image_base": f"0x{image_base:x}",
        "image_size": image_size,
        "section_alignment": section_alignment,
        "file_alignment": file_alignment,
        "subsystem": subsystem,
        "directories": dirs_summary,
        "sections": sections,
        "exports": exports,
        "imports": imports,
        "strings": extract_strings(data),
    }


def section_entropy(data: bytes, offset: int, size: int) -> float:
    if not size or offset >= len(data):
        return 0.0
    block = data[offset:min(offset + size, len(data))]
    counts = [0] * 256
    for value in block:
        counts[value] += 1
    length = len(block)
    import math
    return -sum((count / length) * math.log2(count / length) for count in counts if count)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("paths", nargs="+", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    result = [parse_pe(path) for path in args.paths]
    text = json.dumps(result, ensure_ascii=False, indent=2)
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(text + "\n", encoding="utf-8")
    else:
        print(text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
