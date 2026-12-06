"""Compare an adventure's configured NPC supporter level with its cached experience (Python 3.14+)."""

import argparse
import json
import re
from collections import Counter
from pathlib import Path

from inspect_hero_records import decode_table, select_rows
from inspect_startup_resources import read_resources


def cached_supporters(config, stage_id):
    text = config.read_bytes().decode("utf-8", errors="replace")
    decoder = json.JSONDecoder()
    samples = Counter()
    for brace in re.finditer(r"\{", text):
        try:
            battle, _ = decoder.raw_decode(text, brace.start())
        except json.JSONDecodeError:
            continue
        if battle.get("enter") != stage_id:
            continue
        code = battle.get("use_friend_npc")
        friend = battle.get("friend_data")
        unit = friend.get("unit") if isinstance(friend, dict) else None
        if not isinstance(code, str) or not code or not isinstance(unit, dict) or unit.get("code") != code:
            continue
        if type(unit.get("exp")) is int and type(unit.get("g")) is int:
            samples[code, unit["g"], unit["exp"]] += 1
    return samples


def inspect(gameres, config, stage_id):
    character_path = b"db/character_player.db"
    adventure_path = b"db/level_enter_adventure.db"
    exp_path = b"db/exp.db"
    archive, files = read_resources(gameres, {character_path, adventure_path, exp_path})
    characters = files[character_path]
    pattern = bytes(Counter(characters[i::256]).most_common(1)[0][0] for i in range(256))
    key = stage_id.encode()
    stages, _ = select_rows(decode_table(files[adventure_path], pattern), {key})
    stage = stages[key]
    slots = []
    for column, code in stage.items():
        slot = re.fullmatch(r"supporter_(\d+)", column)
        if slot and code:
            number = slot[1]
            slots.append({"slot": int(number), "code": code, "grade": int(stage[f"grade_s{number}"]),
                          "level": int(stage[f"level_s{number}"])})

    experience, dimensions = select_rows(decode_table(files[exp_path], pattern), None, primary_key="lv")
    tier_columns = [k for k in next(iter(experience.values())) if re.fullmatch(r"tier\d+", k)]
    if not tier_columns:
        raise ValueError("No experience tier columns")
    observations = []
    for (code, grade, exp), count in sorted(cached_supporters(config, stage_id).items()):
        observations.append({
            "code": code, "cache_g": grade, "exp": exp, "fragments": count,
            "configured_slots": [s["slot"] for s in slots if s["code"] == code and s["grade"] == grade],
            "exact_table_matches": [{"row_lv": int(row["lv"]), "column": column}
                                    for row in experience.values() for column in tier_columns
                                    if row[column] == str(exp)],
        })
    return {"resource_build": archive["resource_build"], "stage": stage_id, "configured_supporters": slots,
            "experience_table": dimensions, "observations": observations}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("config_db", type=Path)
    parser.add_argument("stage_id", help="Row key in db/level_enter_adventure.db")
    args = parser.parse_args()
    try:
        result = inspect(args.gameres, args.config_db, args.stage_id)
    except (KeyError, OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, ensure_ascii=False, indent=2))
