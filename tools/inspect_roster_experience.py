"""Project a local GET /heroes roster into minimum EXP samples for ordinary, unboosted heroes."""

import argparse
import json
import sys
from bisect import bisect_right
from pathlib import Path

from inspect_hero_records import character_table_pattern, decode_table, select_rows
from inspect_startup_resources import read_resources


def project_hero(owned, character, experience):
    code, level, cap = owned["hero_id"], owned["level"], owned["level_cap"]
    result = {"hero_id": code, "saved_level": level, "saved_cap": cap}
    if cap is None:
        return {**result, "sample": None, "reason": "unknown level cap"}
    if character["type"] != "character":
        return {**result, "sample": None, "reason": "not an ordinary character"}
    base_grade = int(character["grade"])
    if type(cap) is not int or cap % 10 or not 1 <= base_grade <= cap // 10 <= 6:
        raise ValueError(f"{code}: cap {cap!r} does not identify a valid current star grade")
    if type(level) is not int or not 1 <= level <= cap:
        raise ValueError(f"{code}: invalid saved level {level!r} for cap {cap}")

    tier = f"tier{base_grade}"
    # Row N gives the EXP needed to leave level N. At cap no further threshold applies.
    thresholds = [int(experience[str(n).encode()][tier]) for n in range(1, cap)]
    if thresholds[0] <= 0 or any(a >= b for a, b in zip(thresholds, thresholds[1:])):
        raise ValueError(f"{code}: invalid EXP thresholds in {tier}")
    minimum = 0 if level == 1 else thresholds[level - 2]
    probes = [minimum] if minimum == 0 else [minimum - 1, minimum]
    return {
        **result, "tier": tier,
        "sample": {"code": code, "g": cap // 10, "exp": minimum},
        "boundary": [{"exp": exp, "level": 1 + bisect_right(thresholds, exp)} for exp in probes],
    }


def load_experience_tables(gameres, hero_ids, resource_build):
    chars, exp = b"db/character_player.db", b"db/exp.db"
    archive, files = read_resources(gameres, {chars, exp})
    if resource_build != archive["resource_build"]:
        raise ValueError("Resource build differs from the saved roster")
    pattern = character_table_pattern(files[chars])
    ids = {code.encode() for code in hero_ids}
    characters, _ = select_rows(decode_table(files[chars], pattern), ids)
    experience, _ = select_rows(decode_table(files[exp], pattern), None, primary_key="lv")
    return {key.decode(): row for key, row in characters.items()}, experience


def inspect(gameres, roster):
    heroes = roster["heroes"]
    characters, experience = load_experience_tables(gameres, (h["hero_id"] for h in heroes), roster["resource_build"])
    return {"resource_build": roster["resource_build"], "heroes": [
        project_hero(hero, characters[hero["hero_id"]], experience) for hero in heroes
    ]}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("roster", type=Path, nargs="?", help="GET /heroes JSON file (default: stdin)")
    args = parser.parse_args()
    try:
        raw = sys.stdin.buffer.read() if args.roster is None else args.roster.read_bytes()
        result = inspect(args.gameres, json.loads(raw))
    except (OSError, ValueError, KeyError, TypeError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, indent=2))
