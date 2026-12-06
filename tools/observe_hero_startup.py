"""Sample local STOVE scene and recent command labels from the next game's Sentry scope."""

import argparse
import json
import os
import re
import time
from datetime import datetime, timezone
from pathlib import Path, PureWindowsPath

try:
    from msgpack import unpackb
except ImportError:
    from pip._vendor.msgpack import unpackb


def scope_labels(data):
    scope = unpackb(data, raw=False)
    if not isinstance(scope, dict):
        raise ValueError("Expected one complete Sentry scope")
    executable = scope.get("contexts", {}).get("process", {}).get("executable_path", "")
    if PureWindowsPath(executable).name.lower() != "epicseven.exe":
        return None
    fields = scope.get("extra", {})
    result = {}
    for name in ("scene.current", "net.last_query_cmd"):
        value = fields.get(name)
        result[name] = value if isinstance(value, str) and re.fullmatch(r"[a-zA-Z][a-zA-Z_0-9]{0,63}", value) else None
    return result


def observe(root, output, wait_seconds, run_seconds):
    if not root.is_dir():
        raise ValueError("Game diagnostic directory does not exist")
    # A previous process can leave its last snapshot on disk after a clean exit.
    existing = set(root.glob("*.run"))
    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open("x", encoding="utf-8") as log:
        def emit(event, **fields):
            row = {"observed_utc": datetime.now(timezone.utc).isoformat(), "event": event, **fields}
            print(json.dumps(row), file=log, flush=True)

        emit("armed", old_runs=len(existing), wait_seconds=wait_seconds, run_seconds=run_seconds)
        deadline = time.monotonic() + wait_seconds
        active = None
        previous = None
        last_bytes = None
        incomplete = 0
        hero_seen = None
        while time.monotonic() < deadline:
            candidates = [active] if active else sorted(set(root.glob("*.run")) - existing)
            for folder in candidates:
                try:
                    data = (folder / "__sentry-event").read_bytes()
                except OSError:
                    continue
                if active and data == last_bytes:
                    continue
                try:
                    labels = scope_labels(data)
                except (ValueError, TypeError, AttributeError):
                    incomplete += 1
                    continue
                if labels is None:
                    continue
                if active is None:
                    active = folder
                    deadline = time.monotonic() + run_seconds
                    emit("new_stove_run", run=folder.name)
                last_bytes = data
                if labels != previous:
                    emit("scope", **labels)
                    previous = labels
                if labels["scene.current"] == "unit_ui" and hero_seen is None:
                    hero_seen = time.monotonic()
                break
            if hero_seen is not None and time.monotonic() - hero_seen >= 10:
                break
            time.sleep(0.1 if candidates else 0.25)
        reason = "hero_scene_observed" if hero_seen is not None else ("run_timeout" if active else "no_new_run")
        emit("end", reason=reason, incomplete_reads=incomplete)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path, help="New JSONL file")
    parser.add_argument("--root", type=Path, default=Path(os.environ["LOCALAPPDATA"]) / "epicseven" / ".sentry-native")
    parser.add_argument("--wait-seconds", type=int, default=1800)
    parser.add_argument("--run-seconds", type=int, default=600)
    args = parser.parse_args()
    observe(args.root, args.output, args.wait_seconds, args.run_seconds)
