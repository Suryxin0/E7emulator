"""Build an offline hero detail from installed resources and an owned-hero sample."""

import argparse
import json
from pathlib import Path

from inspect_hero_records import inspect


def build_detail(directory, owned):
    record = inspect(directory, [owned["hero_id"]], include_detail_labels=True)
    hero, = record["heroes"]
    return compose_detail(record["resource_build"], hero, owned)


def compose_detail(resource_build, hero, owned, *, allow_unobserved=False):
    level = owned["level"]
    cap = owned.get("level_cap") if allow_unobserved else owned["level_cap"]
    enhancements = owned.get("skill_enhancements", {}) if allow_unobserved else owned["skill_enhancements"]
    skill_ids = [hero[f"skill{slot}"] for slot in range(1, 4)]
    if set(enhancements).difference(skill_ids) or (not allow_unobserved and set(enhancements) != set(skill_ids)):
        raise ValueError("Skill enhancements must identify the three displayed skills for this hero")
    numbers = [level, *enhancements.values()]
    if cap is not None or not allow_unobserved:
        numbers.append(cap)
    if any(type(value) is not int for value in numbers):
        raise ValueError("Level, level cap and skill enhancements must be integers")
    return {
        "resource_build": resource_build,
        "hero_id": hero["id"],
        "name": hero["name_zhs"],
        **hero["labels_zhs"],
        "level": level,
        "level_cap": cap,
        "level_display": f"Lv. {'Max' if level == cap else level}/{cap}" if cap is not None else None,
        "skills": [{"id": key, "enhancement": enhancements.get(key)} for key in skill_ids],
    }


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("owned_hero", type=Path)
    args = parser.parse_args()
    try:
        owned = json.loads(args.owned_hero.read_text(encoding="utf-8-sig"))
        result = build_detail(args.gameres, owned)
    except (OSError, KeyError, TypeError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, ensure_ascii=False, indent=2))
