"""Inspect startup resources in a STOVE SSRA v4 installation (Python 3.14+)."""

import argparse
import configparser
import json
import re
import struct
from collections import defaultdict
from compression import zstd
from pathlib import Path


def visit_resource_ranges(directory, selected, visit, *, pattern=None):
    """Visit selected index entries with their physical bounds inside individual chunk files."""
    manifest = (directory / "manifest.ssra").read_bytes()
    magic, version, build, num_chunks, num_files, _, names_at, names_size, chunks_at, files_at, _ = (
        struct.unpack_from("<4s5I5Q", manifest)
    )
    if magic != b"SSRA" or version != 4:
        raise ValueError(f"Expected SSRA v4, got {magic!r} format {version}")
    if chunks_at + num_chunks * 32 != files_at or files_at + num_files * 40 != names_at:
        raise ValueError("Unexpected chunk or resource table bounds")
    strings = manifest[names_at:names_at + names_size]
    if len(strings) != names_size or not strings.endswith(b"\0"):
        raise ValueError("Incomplete resource name table")
    names = strings[:-1].split(b"\0")
    if len(names) != num_chunks + num_files:
        raise ValueError("Unexpected number of name entries")
    if pattern is not None:
        selected = selected.union(name for name in names[num_chunks:] if pattern.fullmatch(name))

    groups = defaultdict(list)
    installed = 0
    for i, raw_name in enumerate(names[:num_chunks]):
        part, group, _, data_size, file_size, _ = struct.unpack_from("<IHHQQQ", manifest, chunks_at + 32 * i)
        name = raw_name.decode("ascii")
        if not re.fullmatch(r"[\w-]+\.ssrc", name) or part != len(groups[group]):
            raise ValueError("Unexpected chunk name or order")
        path = directory / "chunks" / name
        present = path.is_file()
        if present:
            if path.stat().st_size != file_size:
                raise ValueError(f"Unexpected chunk size: {name}")
            installed += 1
        groups[group].append((path, data_size, present))

    seen = set()
    resolved = set()
    local_files = 0
    for i in range(num_files):
        _, _, position, packed, unpacked, _, name_at, method, group, _ = struct.unpack_from(
            "<IIQIIIIHHI", manifest, files_at + 40 * i
        )
        if not 0 < name_at < names_size or strings[name_at - 1] != 0:
            raise ValueError("Invalid resource name offset")
        name = strings[name_at:strings.index(0, name_at)]
        seen.add(name)
        for path, size, present in groups[group]:
            if position >= size:
                position -= size
                continue
            if position + packed > size:
                raise ValueError("Resource extends beyond its chunk")
            local_files += int(present)
            if name in selected:
                resolved.add(name)
                visit(name, path, position, packed, unpacked, method, present)
            break
        else:
            raise ValueError("Resource offset falls outside its group")
    if seen != set(names[num_chunks:]) or len(seen) != num_files or resolved != selected:
        raise ValueError("Resource index or selected entries incomplete")

    summary = {
        "format": version, "resource_build": build, "declared_chunks": num_chunks, "installed_chunks": installed,
        "indexed_paths": num_files, "paths_in_installed_chunks": local_files,
    }
    return summary


def visit_resources(directory, selected, visit, *, pattern=None, skip_missing=False):
    """Visit one decoded resource at a time and validate its index and length."""
    def read(name, path, position, packed, unpacked, method, present):
        if not present and skip_missing:
            visit(name, None)
            return
        with path.open("rb") as handle:
            handle.seek(position)
            data = handle.read(packed)
        if method == 1:
            data = zstd.decompress(data)
        elif method != 0:
            raise ValueError(f"Unknown storage method: {method}")
        if len(data) != unpacked:
            raise ValueError(f"Invalid decoded size: {name!r}")
        visit(name, data)

    return visit_resource_ranges(directory, selected, read, pattern=pattern)


def read_resources(directory, selected, *, pattern=None):
    """Return index counts and decoded bytes for a small set of resource paths."""
    contents = {}
    summary = visit_resources(directory, selected, contents.__setitem__, pattern=pattern)
    return summary, contents


def inspect(directory):
    selected = {
        b"ini/resource.ini", b"wnd/login.csb", b"sound/startup.yml", b"server/res/db/background_sub_5.tsv",
        b"gamepad_path_map/hero_config_dedication.json", b"bin64/game64_bin.txt",
    }
    summary, contents = read_resources(directory, selected)
    ini = configparser.ConfigParser(interpolation=None)
    ini.read_string("[resource]\n" + contents[b"ini/resource.ini"].decode())
    labels = set(re.findall(rb"[A-Za-z_][A-Za-z0-9_]*", contents[b"wnd/login.csb"]))
    ui = sorted(s.decode() for s in labels if re.fullmatch(
        rb"(?:btn_select_server|label_selected_server|btn_world_[0-9]+|(?:kor|global|asia|europe|jpn)_server)", s))
    gamepad = json.loads(contents[b"gamepad_path_map/hero_config_dedication.json"])
    return {
        **summary,
        "resource_ini": dict(ini["resource"]), "login_layout_labels": ui,
        "startup_sound_has_audio_table": b"AudioTable" in contents[b"sound/startup.yml"],
        "background_table_columns": contents[b"server/res/db/background_sub_5.tsv"].splitlines()[0].decode().split("\t"),
        "gamepad_config_keys": sorted(gamepad), "game64_text_sections": [
            s.decode("ascii") for s in re.findall(rb"(?m)^\[([A-Za-z0-9_]+)\]\s*$", contents[b"bin64/game64_bin.txt"])
        ],
    }


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    print(json.dumps(inspect(parser.parse_args().gameres), ensure_ascii=False, indent=2))
