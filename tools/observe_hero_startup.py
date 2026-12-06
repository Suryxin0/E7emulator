"""Sample local scene and recent command labels from the next Epic Seven startup."""

import argparse
import hashlib
import json
import os
import re
import struct
import time
from datetime import datetime, timezone
from pathlib import Path, PureWindowsPath

from inspect_cached_team_exp import indexed_config_records, indexed_levels, paired_team_units
from observe_game_hosts import CLIENT_IMAGES

try:
    from msgpack import unpackb
except ImportError:
    from pip._vendor.msgpack import unpackb


def scope_labels(data, client="stove"):
    scope = unpackb(data, raw=False)
    if not isinstance(scope, dict):
        raise ValueError("Expected one complete Sentry scope")
    executable = scope.get("contexts", {}).get("process", {}).get("executable_path", "")
    if PureWindowsPath(executable).name.casefold() != CLIENT_IMAGES[client].casefold():
        return None
    fields = scope.get("extra", {})
    result = {}
    for name in ("scene.current", "net.last_query_cmd"):
        value = fields.get(name)
        result[name] = value if isinstance(value, str) and re.fullmatch(r"[a-zA-Z][a-zA-Z_0-9]{0,63}", value) else None
    return result


class LevelSampler:
    def __init__(self, path):
        self.path = path
        self.last_bytes = None
        self.levels = {}
        self.targets = {}
        self.failed_reads = 0

    def sample(self, emit):
        try:
            data = self.path.read_bytes()
            if data == self.last_bytes:
                return
            _, _, records = indexed_config_records(data)
            levels = indexed_levels(data, records)
        except (OSError, ValueError, struct.error):
            if self.last_bytes is None:
                raise
            self.failed_reads += 1
            return
        baseline = self.last_bytes is None
        if baseline:
            # Keep the two baseline instance IDs in memory, even if the battle fragments later disappear.
            targets = {"c1079": set(), "c2007": set()}
            for unit, peer, _ in paired_team_units(data, targets):
                if peer.get("id") == unit["id"] and peer.get("exp") == unit["exp"]:
                    targets[unit["code"]].add(str(unit["id"]))
            self.targets = {code: ids.pop() for code, ids in targets.items() if len(ids) == 1}
        previous = self.levels
        changes = None if baseline else {
            "added": len(levels.keys() - previous.keys()),
            "removed": len(previous.keys() - levels.keys()),
            "level_changed": sum(levels[key] != previous[key] for key in levels.keys() & previous.keys()),
        }
        emit("level_cache", baseline=baseline, sha256=hashlib.sha256(data).hexdigest(),
             level_keys=len(levels), changes=changes,
             target_levels={code: levels.get(key) for code, key in self.targets.items()})
        self.last_bytes, self.levels = data, levels


def observe(root, output, wait_seconds, run_seconds, config_db=None, stop_scene="unit_ui", client="stove"):
    if not root.is_dir():
        raise ValueError("Game diagnostic directory does not exist")
    # A previous process can leave its last snapshot on disk after a clean exit.
    existing = set(root.glob("*.run"))
    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open("x", encoding="utf-8") as log:
        def emit(event, **fields):
            row = {"observed_utc": datetime.now(timezone.utc).isoformat(), "event": event, **fields}
            print(json.dumps(row), file=log, flush=True)

        sampler = LevelSampler(config_db) if config_db else None
        if sampler:
            sampler.sample(emit)
        emit("armed", client=client, old_runs=len(existing), wait_seconds=wait_seconds, run_seconds=run_seconds,
             stop_scene=stop_scene)
        deadline = time.monotonic() + wait_seconds
        active = None
        previous = None
        last_bytes = None
        incomplete = 0
        scene_seen = None
        while time.monotonic() < deadline:
            if sampler:
                sampler.sample(emit)
            candidates = [active] if active else sorted(set(root.glob("*.run")) - existing)
            for folder in candidates:
                try:
                    data = (folder / "__sentry-event").read_bytes()
                except OSError:
                    continue
                if active and data == last_bytes:
                    continue
                try:
                    labels = scope_labels(data, client)
                except (ValueError, TypeError, AttributeError):
                    incomplete += 1
                    continue
                if labels is None:
                    continue
                if active is None:
                    active = folder
                    deadline = time.monotonic() + run_seconds
                    emit(f"new_{client}_run", run=folder.name)
                last_bytes = data
                if labels != previous:
                    emit("scope", **labels)
                    previous = labels
                if labels["scene.current"] == stop_scene and scene_seen is None:
                    scene_seen = time.monotonic()
                break
            if scene_seen is not None and time.monotonic() - scene_seen >= 10:
                break
            time.sleep(0.1 if candidates else 0.25)
        reason = "run_timeout" if active else "no_new_run"
        if scene_seen is not None:
            reason = "lobby_observed" if stop_scene == "lobby" else "hero_scene_observed"
        emit("end", reason=reason, incomplete_reads=incomplete,
             config_read_errors=sampler.failed_reads if sampler else 0)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path, help="New JSONL file")
    parser.add_argument("--client", choices=CLIENT_IMAGES, default="stove", help="Game distribution (default: stove)")
    parser.add_argument("--root", type=Path, help="Override the selected client's Sentry directory")
    parser.add_argument("--wait-seconds", type=int, default=1800)
    parser.add_argument("--run-seconds", type=int, default=600)
    parser.add_argument("--config-db", type=Path, help="Sample changes to indexed hero levels in this STOVE config.db")
    parser.add_argument("--stop-scene", choices=("unit_ui", "lobby"), default="unit_ui",
                        help="Finish ten seconds after the first observation of this scene")
    args = parser.parse_args()
    root = args.root or Path(os.environ["LOCALAPPDATA"]) / Path(CLIENT_IMAGES[args.client]).stem / ".sentry-native"
    observe(root, args.output, args.wait_seconds, args.run_seconds, args.config_db, args.stop_scene, args.client)
