"""Serve the local test account's hero details over loopback HTTP (Python 3.14+)."""

import argparse
import json
import re
import sqlite3
import subprocess
from contextlib import closing
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

from hero_detail import compose_detail
from inspect_hero_records import inspect
from observe_hero_traffic import established_ipv4_tcp, now


ROOT = Path(__file__).resolve().parents[1]


class HeroAccount:
    def __init__(self, gameres, save):
        self.save = save
        samples = [json.loads(path.read_text(encoding="utf-8-sig"))
                   for path in sorted((ROOT / "examples/owned_hero").glob("*.json"))]
        catalog = inspect(gameres, [sample["hero_id"] for sample in samples], include_detail_labels=True)
        self.build = catalog["resource_build"]
        self.heroes = {hero["id"]: hero for hero in catalog["heroes"]}
        save.parent.mkdir(parents=True, exist_ok=True)
        with closing(sqlite3.connect(save)) as db, db:
            db.execute("""CREATE TABLE IF NOT EXISTS owned_heroes (
                hero_id TEXT PRIMARY KEY, level INTEGER NOT NULL,
                level_cap INTEGER, skill_enhancements TEXT NOT NULL
            )""")
            db.executemany("""INSERT INTO owned_heroes VALUES (?, ?, ?, ?)
                              ON CONFLICT(hero_id) DO NOTHING""",
                           [(s["hero_id"], s["level"], s.get("level_cap"),
                             json.dumps(s.get("skill_enhancements", {}))) for s in samples])

    def detail(self, hero_id, *, level=None):
        if hero_id not in self.heroes:
            raise KeyError(hero_id)
        with closing(sqlite3.connect(self.save)) as db, db:
            db.row_factory = sqlite3.Row
            if level is None:
                row = db.execute("SELECT * FROM owned_heroes WHERE hero_id = ?", (hero_id,)).fetchone()
            else:
                row = db.execute("""UPDATE owned_heroes SET level = ? WHERE hero_id = ?
                                    AND (level_cap IS NULL OR level_cap >= ?) RETURNING *""",
                                 (level, hero_id, level)).fetchone()
                if row is None:
                    raise ValueError("Level exceeds the hero's saved level cap")
            owned = dict(row)
            owned["skill_enhancements"] = json.loads(owned["skill_enhancements"])
            return compose_detail(self.build, self.heroes[hero_id], owned, allow_unobserved=True)


class HeroHandler(BaseHTTPRequestHandler):
    def setup(self):
        super().setup()
        if self.server.trace_peer:
            endpoints = (*self.client_address, *self.connection.getsockname())
            try:
                self.peer_pid = next((pid for *addresses, pid in established_ipv4_tcp(timeout=5)
                                      if tuple(addresses) == endpoints), None)
            except (OSError, subprocess.SubprocessError):
                self.peer_pid = None
            self.trace("tcp_accept")

    def trace(self, event, **fields):
        record = {"time": now(), "event": event, "peer_port": self.client_address[1],
                  "peer_pid": self.peer_pid, **fields}
        print(json.dumps(record), flush=True)

    def send_json(self, status, data):
        body = json.dumps(data, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)
        if self.server.trace_peer:
            self.trace("http_response", status=status, hero_id=data.get("hero_id"), level=data.get("level"))

    def read_level(self):
        length = int(self.headers.get("Content-Length", "0"))
        if not 0 < length <= 4096:
            raise ValueError("Expected a small JSON object containing level")
        data = json.loads(self.rfile.read(length))
        if not isinstance(data, dict) or set(data) != {"level"}:
            raise ValueError("Expected a JSON object containing only level")
        level = data["level"]
        if type(level) is not int or not 1 <= level <= 2**63 - 1:
            raise ValueError("Expected a positive integer level that fits in the save")
        return level

    def serve_detail(self, *, edit):
        route = r"/heroes/([a-zA-Z0-9_]+)/level" if edit else r"/heroes/([a-zA-Z0-9_]+)"
        match = re.fullmatch(route, self.path)
        if not match:
            self.send_json(404, {"error": "Unknown route"})
            return
        try:
            level = self.read_level() if edit else None
            detail = self.server.account.detail(match[1], level=level)
        except KeyError:
            self.send_json(404, {"error": "Unknown hero"})
        except ValueError as error:
            self.send_json(400, {"error": str(error)})
        except sqlite3.Error:
            self.send_json(500, {"error": "Could not access the local account save"})
        else:
            self.send_json(200, detail)

    def do_GET(self):
        self.serve_detail(edit=False)

    def do_PUT(self):
        self.serve_detail(edit=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("--save", type=Path, default=ROOT / "local/hero-account.sqlite")
    parser.add_argument("--port", type=int, default=8765)
    parser.add_argument("--trace-peer", action="store_true", help="Report Windows loopback peer PID and response")
    args = parser.parse_args()
    with ThreadingHTTPServer(("127.0.0.1", args.port), HeroHandler) as server:
        server.trace_peer = args.trace_peer
        server.account = HeroAccount(args.gameres, args.save)
        print(f"http://127.0.0.1:{server.server_port}", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
