"""Check paired team and team_info JSON fragments for selected heroes in a local config.db."""

import argparse
import hashlib
import json
import re
import struct
from collections import Counter
from pathlib import Path

from inspect_hero_records import ENTRY, HEADER_SIZE, SIGNATURE


TEAM = re.compile(r'"team"\s*:\s*(?=\{)')
TEAM_INFO = re.compile(r'\s*,\s*"team_info"\s*:\s*(?=\{)')
POINTER = struct.Struct("<BI")


def indexed_config_records(data):
    """Walk the hash buckets of a plain PLPcK v1 settings file, not the free space."""
    if len(data) < HEADER_SIZE + 5 or not data.startswith(SIGNATURE):
        raise ValueError("Expected a plain PLPcK v1 settings file")
    header_size, = struct.unpack_from("<H", data, 6)
    bucket_count, = struct.unpack_from("<I", data, 21)
    size, kind = struct.unpack_from("<IB", data, HEADER_SIZE)
    index_end = HEADER_SIZE + size
    if (header_size != HEADER_SIZE or kind != 1 or bucket_count == 0
            or size != 5 + POINTER.size * bucket_count or index_end > len(data)):
        raise ValueError("Invalid settings index")

    records = {}
    keys = set()
    for high, low in POINTER.iter_unpack(data[HEADER_SIZE + 5:index_end]):
        offset = (high << 32) | low
        while offset:
            if offset in records or not index_end <= offset <= len(data) - ENTRY.size:
                raise ValueError("Repeated or out-of-range record pointer")
            size, kind, key_size, value_size, high, low = ENTRY.unpack_from(data, offset)
            end = offset + size
            if kind != 2 or size != ENTRY.size + key_size + value_size or end > len(data):
                raise ValueError("Invalid indexed settings record")
            key_start = offset + ENTRY.size
            value_start = key_start + key_size
            key = data[key_start:value_start]
            if key in keys:
                raise ValueError("Duplicate indexed settings key")
            keys.add(key)
            records[offset] = (value_start, end, key)
            offset = (high << 32) | low

    previous_end = index_end
    for offset, (_, end, _) in sorted(records.items()):
        if offset < previous_end:
            raise ValueError("Overlapping indexed settings records")
        previous_end = end
    return bucket_count, index_end, records


def inspect_index(path, hero_ids):
    data = path.read_bytes()
    buckets, index_end, records = indexed_config_records(data)
    heroes = {}
    for hero in sorted(set(hero_ids)):
        needle = json.dumps(hero, ensure_ascii=False).encode("utf-8")
        locations = [m.start() for m in re.finditer(re.escape(needle), data)]
        in_values = []
        outside_records = []
        for pos in locations:
            if any(start <= pos and pos + len(needle) <= end for start, end, _ in records.values()):
                in_values.append(pos)
            elif pos >= index_end and all(pos >= end or pos + len(needle) <= off
                                          for off, (_, end, _) in records.items()):
                outside_records.append(pos)
        bare = hero.encode("utf-8")
        heroes[hero] = {"quoted_id_offsets": locations, "indexed_value_offsets": in_values,
                        "outside_index_and_records_offsets": outside_records,
                        "id_substring_count_in_indexed_values":
                            sum(data.count(bare, start, end) for start, end, _ in records.values())}
    modes = []
    for start, end, key in records.values():
        if b"unit_detail_mode" in key and data[start:end] in (b"sEquip\0", b"sGrowth\0"):
            modes.append(data[start + 1:end - 1].decode("ascii"))
    occupied = index_end + sum(end - off for off, (_, end, _) in records.items())
    return {"file": path.name, "sha256": hashlib.sha256(data).hexdigest(),
            "bytes": len(data), "hash_buckets": buckets, "indexed_records": len(records),
            "bytes_outside_index_and_records": len(data) - occupied,
            "indexed_known_unit_detail_modes": sorted(modes), "heroes": heroes}


def paired_team_units(data, hero_ids):
    text = data.decode("utf-8", errors="replace")
    decoder = json.JSONDecoder()
    for marker in TEAM.finditer(text):
        try:
            team, end = decoder.raw_decode(text, marker.end())
            sibling = TEAM_INFO.match(text, end)
            if sibling is None:
                continue
            info, _ = decoder.raw_decode(text, sibling.end())
        except json.JSONDecodeError:
            continue
        units = team.get("units")
        by_instance = info.get("units")
        if not isinstance(units, list) or not isinstance(by_instance, dict):
            continue
        for member in units:
            unit = member.get("unit") if isinstance(member, dict) else None
            if not isinstance(unit, dict) or unit.get("code") not in hero_ids:
                continue
            peer = by_instance.get(str(unit["id"])) if "id" in unit else None
            if not isinstance(peer, dict) or type(unit.get("exp")) is not int:
                continue
            yield unit, peer, team


def inspect(path, hero_ids):
    return [{
        "hero_code": unit["code"],
        "unit_exp": unit["exp"],
        "team_info_exp_matches": type(peer.get("exp")) is int and peer["exp"] == unit["exp"],
        "unit_has_level_field": "level" in unit or "lv" in unit,
        "team_has_level_field": "level" in team,
    } for unit, peer, team in paired_team_units(path.read_bytes(), hero_ids)]


def indexed_levels(data, records):
    levels = {}
    for start, end, key in records.values():
        match = re.fullmatch(rb"game\.unit\.([0-9]+)\.lv\0", key)
        if not match:
            continue
        if end - start != 9 or data[start:start + 1] != b"n":
            raise ValueError("Unexpected indexed unit level encoding")
        level, = struct.unpack_from("<d", data, start + 1)
        if not level.is_integer() or level < 1:
            raise ValueError("Expected a positive integer in an indexed unit level")
        levels[match[1].decode("ascii")] = int(level)
    return levels


def inspect_level_summaries(path, hero_ids):
    data = path.read_bytes()
    _, _, records = indexed_config_records(data)
    levels = indexed_levels(data, records)

    samples = Counter()
    for unit, peer, _ in paired_team_units(data, hero_ids):
        if type(peer.get("exp")) is int and peer["exp"] == unit["exp"] and type(unit.get("g")) is int:
            samples[unit["code"], str(unit["id"]), unit["g"], unit["exp"]] += 1
    return {
        "file": path.name, "sha256": hashlib.sha256(data).hexdigest(),
        "indexed_records": len(records), "indexed_level_keys": len(levels),
        "samples": [
            {"hero_code": code, "current_grade": grade, "unit_exp": exp,
             "matching_fragments": count, "indexed_level": levels.get(instance)}
            for (code, instance, grade, exp), count in sorted(samples.items())
        ],
    }


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("config_db", type=Path)
    parser.add_argument("hero_ids", nargs="+")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--check-index", action="store_true",
                      help="Classify exact quoted hero IDs against the current PLPcK record index")
    mode.add_argument("--level-summaries", action="store_true",
                      help="Join paired battle fragments to indexed level keys by instance ID")
    args = parser.parse_args()
    try:
        reader = inspect_level_summaries if args.level_summaries else inspect
        if args.check_index:
            reader = inspect_index
        result = reader(args.config_db, args.hero_ids)
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, indent=2))
