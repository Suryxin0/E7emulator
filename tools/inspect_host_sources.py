"""Locate previously observed hostnames in the archived STOVE build 23 and selected local files."""

import argparse
import json
import re
from collections import Counter
from pathlib import Path

from inspect_hero_records import HEADER_SIZE, SIGNATURE, decode_table
from inspect_startup_resources import read_resources, visit_resources


HOSTS = (
    "live-a-star-epic.game.playstove.com", "live-a-gate-epic.game.playstove.com",
    "epic7-sc.game.playstove.com", "epic7-qa-sc.game.playstove.com",
    "ak-live-version.game.playstove.com", "epic-down.game.playstove.com",
    "api.onstove.com", "static-resource.onstove.com", "update.cdn.smilegate.com",
    "epic7pc-dl.game.onstove.com",
)
FRAGMENTS = ("live-a-star", "live-a-gate", "epic7-sc", "epic7-qa-sc", "ak-live-version",
             "epic-down", "game.playstove.com", "world_asia")
NEEDLES = {text: (text.encode("ascii"), text.encode("utf-16le")) for text in (*HOSTS, *FRAGMENTS)}
DATA_PATH = re.compile(rb".*\.(?:bin|db|dat|json|txt|tsv|ini|yml|opt|work)", re.IGNORECASE)


def inspect(snapshot, additional):
    counts = Counter()
    matches = {}
    fragments = {}
    gameres = snapshot / "game/gameres"
    character = b"db/character_player.db"
    _, sample = read_resources(gameres, {character})
    raw = sample[character]
    pattern = bytes(Counter(raw[i::256]).most_common(1)[0][0] for i in range(256))
    signatures = {
        bytes(byte ^ pattern[(phase + i) % 256] for i, byte in enumerate(SIGNATURE))
        for phase in range(256)
    }

    def scan(source, data):
        lowered = data.lower()
        for terms, output in ((HOSTS, matches), (FRAGMENTS, fragments)):
            found = [term for term in terms if any(needle in lowered for needle in NEEDLES[term])]
            if found:
                output[source] = found

    def resource(name, data):
        if data is None:
            counts["uninstalled_candidates"] += 1
            return
        counts["installed_candidates"] += 1
        path = name.decode("ascii")
        scan(path, data)
        if name.endswith(b".db") and data[:len(SIGNATURE)] in signatures:
            decoded = decode_table(data, pattern)
            if decoded[-HEADER_SIZE:][:len(SIGNATURE)] != SIGNATURE:
                raise ValueError(f"Invalid decoded table footer: {path}")
            counts["decoded_tables"] += 1
            scan("table/" + path, decoded)

    visit_resources(gameres, set(), resource, pattern=DATA_PATH, skip_missing=True)
    for path in sorted((snapshot / "game").rglob("*")):
        if path.suffix.lower() in {".exe", ".dll", ".xem", ".json", ".upf"}:
            counts["native_and_metadata"] += 1
            scan(str(path.relative_to(snapshot)), path.read_bytes())
    for path in sorted((snapshot / "launcher-metadata").glob("*.json")):
        counts["native_and_metadata"] += 1
        scan(str(path.relative_to(snapshot)), path.read_bytes())
    for idx, path in enumerate(additional):
        counts["additional_files"] += 1
        scan(f"additional[{idx}]", path.read_bytes())
    return {"hosts": HOSTS, "counts": counts, "matches": matches, "fragment_matches": fragments}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("snapshot", type=Path)
    parser.add_argument("additional", type=Path, nargs="*")
    args = parser.parse_args()
    print(json.dumps(inspect(args.snapshot, args.additional), indent=2))
