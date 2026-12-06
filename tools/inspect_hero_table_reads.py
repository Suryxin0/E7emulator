"""Compare STOVE startup file reads with selected build-specific SSRA table ranges."""

import argparse
import csv
import json
import re
from collections import defaultdict
from pathlib import Path, PureWindowsPath

from inspect_startup_resources import visit_resource_ranges


TABLES = {"db/character_player.db", "db/exp.db", "db/account_growth_index.db", "db/account_growth_index_reward.db"}


def inspect(gameres, trace):
    tables = {}
    names_by_size = defaultdict(list)
    by_chunk = defaultdict(list)
    candidate_reads = []

    def collect(name, path, offset, packed, unpacked, method, present):
        resource = name.decode()
        names_by_size[path.name, packed].append(resource)
        if resource in TABLES:
            tables[resource] = {"chunk": path.name, "start": offset, "packed_bytes": packed, "matches": {}}
            by_chunk[path.name].append(tables[resource])

    archive = visit_resource_ranges(gameres, set(), collect, pattern=re.compile(rb".+"))
    if tables.keys() != TABLES:
        raise ValueError("One or more selected tables are missing from the manifest")
    with trace.open(encoding="utf-8-sig", newline="") as stream:
        rows = csv.DictReader(stream)
        if not {"operation", "time", "path", "bytes"} <= set(rows.fieldnames or []):
            raise ValueError("Expected a Trace-StoveStartupFiles CSV")
        offset_column = "offset" in rows.fieldnames
        for row in rows:
            if row["operation"] != "read":
                continue
            path = PureWindowsPath(row["path"].lower())
            if path.parent.parts[-2:] != ("gameres", "chunks") or path.name not in by_chunk:
                continue
            count = int(row["bytes"], 0)
            offset = int(row["offset"], 0) if row.get("offset") else None
            if count <= 0:
                continue
            same_size = names_by_size.get((path.name, count), [])
            if offset is None and len(same_size) == 1 and same_size[0].startswith("db/"):
                candidate_reads.append((row["time"], same_size[0]))
            for table in by_chunk[path.name]:
                start, size = table["start"], table["packed_bytes"]
                if offset is None:
                    if count != size:
                        continue
                    kind = "same_size_without_offset"
                elif offset <= start and offset + count >= start + size:
                    kind = "covers_entire_range"
                elif offset < start + size and offset + count > start:
                    kind = "overlaps_part"
                else:
                    continue
                match = table["matches"].setdefault(kind, {"count": 0, "first_trace_time": row["time"]})
                match["count"] += 1
                match["first_trace_time"] = min(match["first_trace_time"], row["time"])
    for table in tables.values():
        table["resources_with_same_packed_size_in_chunk"] = len(names_by_size[table["chunk"], table["packed_bytes"]])
    result = {"resource_build": archive["resource_build"], "trace_has_offset_column": offset_column, "tables": tables}
    if not offset_column and all("same_size_without_offset" in table["matches"] for table in tables.values()):
        times = [table["matches"]["same_size_without_offset"]["first_trace_time"] for table in tables.values()]
        start, end = min(times), max(times)
        candidates = {name for timestamp, name in candidate_reads if start <= timestamp <= end}
        result["unique_size_db_candidates_in_target_chunks"] = {
            "from": start, "through": end, "distinct_tables": len(candidates),
        }
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("files_csv", type=Path)
    args = parser.parse_args()
    try:
        result = inspect(args.gameres, args.files_csv)
    except (ValueError, OSError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, indent=2))
