"""Read selected UI markers from one Epic Seven Sentry session on disk."""

import argparse
import hashlib
import json
from datetime import datetime, timezone
from pathlib import Path

try:
    from msgpack import Unpacker
except ImportError:
    from pip._vendor.msgpack import Unpacker


# Only export UI controls verified in the hero/lobby comparison.
CONTROLS = {
    ("lobby", "quick_menu_renew", "btn_unit_detail"),
    ("unit_ui", "quick_menu_renew", "btn_scene_lobby"),
    ("unit_ui", "msgbox", "btn_default"),
    ("unit_ui", "unit_list", "btn_empty"),
    ("unit_ui", "inventory_equip_popup", "btn_close"),
    ("lobby", "msgbox", "btn_default"),
}


def inspect(run_dir):
    sources = {}
    events = []
    for path in sorted(run_dir.glob("__sentry-breadcrumb[12]")):
        data = path.read_bytes()
        decoder = Unpacker(raw=False)
        decoder.feed(data)
        last_complete = 0
        count = 0
        for record in decoder:
            last_complete = decoder.tell()
            count += 1
            category = record.get("category")
            if category == "ui.click":
                fields = record.get("data", {})
                control = (fields.get("scene"), fields.get("ui"), fields.get("button"))
                if control not in CONTROLS:
                    continue
                event = dict(zip(("scene", "ui", "button"), control))
            elif category == "app.exit":
                event = {}
            else:
                continue
            time = datetime.fromisoformat(record["timestamp"])
            if time.tzinfo is None:
                raise ValueError("Expected a timestamp with a UTC offset")
            events.append({"time": time.astimezone(timezone.utc).isoformat(timespec="microseconds"),
                           "category": category, **event})
        if last_complete != len(data):
            raise ValueError(f"Incomplete MessagePack record in {path.name}")
        sources[path.name] = {"sha256": hashlib.sha256(data).hexdigest(), "records": count}
    if not sources:
        raise ValueError("No breadcrumb files in the selected session directory")
    return {"sources": sources, "events": sorted(events, key=lambda event: event["time"])}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("run_dir", type=Path, help="One .run folder under the client's .sentry-native directory")
    args = parser.parse_args()
    try:
        result = inspect(args.run_dir)
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, indent=2))
