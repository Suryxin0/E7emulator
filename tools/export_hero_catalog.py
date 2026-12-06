"""Prepare the C# server's static hero catalog from a saved installation."""

import argparse
import json
from pathlib import Path

from inspect_hero_records import inspect
from inspect_roster_experience import load_experience_tables


def export_catalog(gameres, output):
    examples = Path(__file__).resolve().parents[1] / "examples"
    codes = sorted({path.stem for folder in ("main_account", "owned_hero")
                    for path in (examples / folder).glob("*.json")})
    records = inspect(gameres, codes, include_detail_labels=True)
    build = records["resource_build"]
    characters, experience = load_experience_tables(gameres, codes, build)
    heroes = {}
    for hero in records["heroes"]:
        code = hero["id"]
        heroes[code] = {
            "name": hero["name_zhs"], **hero["labels_zhs"],
            "skills": [hero[f"skill{slot}"] for slot in range(1, 4)],
            "type": characters[code]["type"], "base_grade": int(characters[code]["grade"]),
        }
    # Entry zero is the minimum for level 1. Row N gives the minimum for level N+1.
    minimum_exp = {
        grade: [0] + [int(experience[str(level).encode()][f"tier{grade}"])
                      for level in range(1, len(experience) + 1)]
        for grade in sorted({hero["base_grade"] for hero in heroes.values()})
    }
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps({"resource_build": build, "heroes": heroes, "minimum_exp": minimum_exp},
                                 ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    export_catalog(args.gameres, args.output)
