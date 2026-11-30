"""Replay a lobby and hero-list observation using ordered local owned-hero samples."""

import argparse
import json
from pathlib import Path

from hero_detail import compose_detail
from inspect_hero_records import inspect


def replay(directory, members, actions):
    catalog = inspect(directory, [member["hero_id"] for member in members], include_detail_labels=True)
    details = [
        compose_detail(catalog["resource_build"], hero, member, allow_unobserved=True)
        for hero, member in zip(catalog["heroes"], members, strict=True)
    ]
    roster = [
        {"position": i, "hero_id": hero["hero_id"], "name": hero["name"], "level": hero["level"]}
        for i, hero in enumerate(details, start=1)
    ]
    screen = "lobby"
    selected = None
    events = []
    for action in actions:
        if action == "open" and screen == "lobby":
            screen = "heroes"
            selected = 1 if roster else None
        elif action == "lobby" and screen == "heroes":
            screen = "lobby"
            selected = None
        elif screen == "heroes" and action.isascii() and action.isdecimal() and 1 <= int(action) <= len(roster):
            selected = int(action)
        else:
            raise ValueError(f"Cannot perform {action!r} on {screen} with {len(roster)} roster entries")
        events.append({
            "action": action,
            "screen": screen,
            "selected_position": selected,
            "detail": details[selected - 1] if selected is not None else None,
        })
    return {"roster": roster, "events": events}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("--members", type=Path, nargs="+", required=True, help="Owned samples in displayed order")
    parser.add_argument("--actions", nargs="+", required=True, help="open, a one-based list position, or lobby")
    args = parser.parse_args()
    try:
        members = [json.loads(path.read_text(encoding="utf-8-sig")) for path in args.members]
        result = replay(args.gameres, members, args.actions)
    except (OSError, KeyError, TypeError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, ensure_ascii=False, indent=2))
