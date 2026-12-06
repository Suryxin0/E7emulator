"""Read selected STOVE character rows and their Simplified Chinese names."""

import argparse
import json
import struct
from collections import Counter
from pathlib import Path

from inspect_startup_resources import read_resources


SIGNATURE = b"PLPcK\x01"
HEADER_SIZE = 38
ENTRY = struct.Struct("<IBBIBI")


def character_table_pattern(raw):
    # Zero-filled parts of the character table dominate each of the 256 positions in build 23.
    return bytes(Counter(raw[i::256]).most_common(1)[0][0] for i in range(256))


def decode_table(raw, pattern):
    phases = [i for i in range(256) if bytes(raw[j] ^ pattern[(i + j) % 256]
                                              for j in range(len(SIGNATURE))) == SIGNATURE]
    if len(phases) != 1:
        raise ValueError("Cannot uniquely identify the PLPcK table signature")
    decoded = bytearray(len(raw))
    for i in range(256):
        mask = pattern[(i + phases[0]) % 256]
        decoded[i::256] = raw[i::256].translate(bytes(value ^ mask for value in range(256)))
    return decoded


def select_rows(table, wanted, *, primary_key="id"):
    """Read requested rows, or all rows when wanted is None, validating the indexed key."""
    end = len(table) - HEADER_SIZE
    if table[end:end + len(SIGNATURE)] != SIGNATURE or table[HEADER_SIZE + 4] != 1:
        raise ValueError("Unexpected table footer or index")
    pos = HEADER_SIZE + struct.unpack_from("<I", table, HEADER_SIZE)[0]
    entries = {}
    while pos < end:
        size, kind, key_size, value_size, _, _ = ENTRY.unpack_from(table, pos)
        if kind != 2 or size != ENTRY.size + key_size + value_size or pos + size > end:
            raise ValueError(f"Invalid table entry at {pos}")
        key_at = pos + ENTRY.size
        key = bytes(table[key_at:key_at + key_size])
        if key in entries:
            raise ValueError(f"Duplicate entry at {pos}")
        entries[key] = bytes(table[key_at + key_size:pos + size])
        pos += size
    if pos != end:
        raise ValueError("Invalid end of entries")

    num_cols, = struct.unpack("<I", entries[b"\tcols"])
    num_rows, = struct.unpack("<I", entries[b"\trows"])
    columns = [entries[f"\t{i}".encode()].decode() for i in range(num_cols)]
    if columns[0] != primary_key or len(set(columns)) != num_cols:
        raise ValueError("Invalid column schema")
    if len(entries) != 2 + num_cols + 2 * num_rows:
        raise ValueError("Entry count does not agree with table dimensions")
    selected = {}
    seen = set()
    for i in range(num_rows):
        key = entries[f"\t\t{i}".encode()]
        value = entries[key]
        if key in seen or not value.startswith(key + b"\0"):
            raise ValueError(f"Inconsistent row ID at index {i}")
        if not value.endswith(b"\0") or value.count(b"\0") != num_cols:
            raise ValueError(f"Unexpected field count at index {i}")
        seen.add(key)
        if wanted is None or key in wanted:
            selected[key] = dict(zip(columns, value[:-1].decode().split("\0"), strict=True))
    if wanted is not None:
        missing = wanted.difference(selected)
        if missing:
            raise ValueError("Missing row IDs: " + ", ".join(key.decode() for key in sorted(missing)))
    return selected, {"rows": num_rows, "columns": num_cols}


def detail_label_keys(row):
    return {
        "attribute": f"hero_ele_{row['ch_attribute']}",
        "role": f"ui_hero_role_{row['role']}",
        "zodiac": f"{row['zodiac_sphere2']}_nm",
    }


def inspect(directory, hero_ids, *, include_detail_labels=False):
    characters = b"db/character_player.db"
    texts = b"text/zhs/text.db"
    archive, files = read_resources(directory, {characters, texts})
    raw = files[characters]
    pattern = character_table_pattern(raw)
    rows, character_counts = select_rows(decode_table(raw, pattern), {k.encode() for k in hero_ids})
    name_keys = {row["name"].encode() for row in rows.values()}
    if include_detail_labels:
        for row in rows.values():
            name_keys.update(key.encode() for key in detail_label_keys(row).values())
    names, text_counts = select_rows(decode_table(files[texts], pattern), name_keys)
    fields = ("id", "name", "ch_attribute", "role", "zodiac_sphere2", "skill1", "skill2", "skill3")
    heroes = []
    for identifier in hero_ids:
        row = rows[identifier.encode()]
        hero = {**{field: row[field] for field in fields}, "name_zhs": names[row["name"].encode()]["text"]}
        if include_detail_labels:
            hero["labels_zhs"] = {field: names[key.encode()]["text"] for field, key in detail_label_keys(row).items()}
        heroes.append(hero)
    return {"resource_build": archive["resource_build"], "character_table": character_counts,
            "zhs_text_table": text_counts, "heroes": heroes}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("hero_ids", nargs="+")
    args = parser.parse_args()
    try:
        result = inspect(args.gameres, args.hero_ids)
    except ValueError as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, ensure_ascii=False, indent=2))
