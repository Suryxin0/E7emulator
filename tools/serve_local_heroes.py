"""Serve the local test account's hero details over loopback HTTP (Python 3.14+)."""

import argparse
import json
import re
import sqlite3
import subprocess
from contextlib import closing
from functools import cached_property
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

from hero_detail import compose_detail
from inspect_hero_records import inspect
from inspect_roster_experience import load_experience_tables, project_hero
from observe_hero_traffic import established_ipv4_tcp, now


ROOT = Path(__file__).resolve().parents[1]
PROFILES = {
    "legacy": ("owned_hero", "hero-account.sqlite"),
    "main": ("main_account", "main-account.sqlite"),
}


class AmbiguousHeroCode(Exception):
    pass


class UnitDataError(Exception):
    pass


def prepare_owned_heroes(db):
    columns = {row[1] for row in db.execute("PRAGMA table_info(owned_heroes)")}
    migrate = bool(columns) and "instance_id" not in columns
    if migrate:
        db.execute("ALTER TABLE owned_heroes RENAME TO owned_heroes_before_instances")
    db.execute("""CREATE TABLE IF NOT EXISTS owned_heroes (
        instance_id INTEGER PRIMARY KEY AUTOINCREMENT, hero_id TEXT NOT NULL,
        level INTEGER NOT NULL, level_cap INTEGER, skill_enhancements TEXT NOT NULL
    )""")
    if migrate:
        db.execute("""INSERT INTO owned_heroes (instance_id, hero_id, level, level_cap, skill_enhancements)
                      SELECT rowid, hero_id, level, level_cap, skill_enhancements
                      FROM owned_heroes_before_instances""")
        db.execute("DROP TABLE owned_heroes_before_instances")


class HeroAccount:
    def __init__(self, gameres, save, profile="legacy"):
        self.save = save
        self.gameres = gameres
        samples_dir = ROOT / "examples" / PROFILES[profile][0]
        samples = [json.loads(path.read_text(encoding="utf-8-sig"))
                   for path in sorted(samples_dir.glob("*.json"))]
        if not samples:
            raise ValueError(f"No hero samples found in {samples_dir}")
        catalog = inspect(gameres, [sample["hero_id"] for sample in samples], include_detail_labels=True)
        self.build = catalog["resource_build"]
        self.heroes = {hero["id"]: hero for hero in catalog["heroes"]}
        save.parent.mkdir(parents=True, exist_ok=True)
        with closing(sqlite3.connect(save)) as db, db:
            db.execute("BEGIN IMMEDIATE")
            db.execute("CREATE TABLE IF NOT EXISTS account_profile (name TEXT NOT NULL)")
            stored = db.execute("SELECT name FROM account_profile").fetchone()
            if stored is None:
                # Saves created before profiles existed used the legacy samples.
                old_save = db.execute("SELECT 1 FROM sqlite_schema WHERE type='table' AND name='owned_heroes'").fetchone()
                stored = ("legacy" if old_save else profile,)
                db.execute("INSERT INTO account_profile VALUES (?)", stored)
            if stored[0] != profile:
                raise ValueError(f"Save belongs to profile {stored[0]!r}, requested {profile!r}: {save}")
            prepare_owned_heroes(db)
            db.executemany("""INSERT INTO owned_heroes (hero_id, level, level_cap, skill_enhancements)
                              SELECT ?1, ?2, ?3, ?4 WHERE NOT EXISTS
                              (SELECT 1 FROM owned_heroes WHERE hero_id = ?1)""",
                           [(s["hero_id"], s["level"], s.get("level_cap"),
                             json.dumps(s.get("skill_enhancements", {}))) for s in samples])

    def detail_from_row(self, row):
        owned = dict(row)
        owned["skill_enhancements"] = json.loads(owned["skill_enhancements"])
        return compose_detail(self.build, self.heroes[owned["hero_id"]], owned, allow_unobserved=True)

    @cached_property
    def experience_tables(self):
        return load_experience_tables(self.gameres, self.heroes, self.build)

    def unit_from_row(self, row):
        code = row["hero_id"]
        try:
            characters, experience = self.experience_tables
            sample = project_hero(row, characters[code], experience)["sample"] or {}
        except (OSError, KeyError, ValueError) as error:
            raise UnitDataError(f"Could not derive EXP for {code} from the save and resources") from error
        return {"id": row["instance_id"], "code": code, "g": sample.get("g"), "exp": sample.get("exp"),
                "level": row["level"], "level_cap": row["level_cap"]}

    def roster(self, *, instances=False):
        render = self.unit_from_row if instances else self.detail_from_row
        collection = "units" if instances else "heroes"
        with closing(sqlite3.connect(self.save)) as db:
            db.row_factory = sqlite3.Row
            rows = db.execute("SELECT * FROM owned_heroes ORDER BY hero_id, instance_id")
            return {"resource_build": self.build, collection: [
                render(row) for row in rows if row["hero_id"] in self.heroes
            ]}

    def detail(self, hero_id, *, level=None, by_instance=False):
        with closing(sqlite3.connect(self.save)) as db, db:
            db.row_factory = sqlite3.Row
            if level is not None:
                db.execute("BEGIN IMMEDIATE")
            column = "instance_id" if by_instance else "hero_id"
            rows = db.execute(f"SELECT * FROM owned_heroes WHERE {column} = ? LIMIT 2", (hero_id,)).fetchall()
            if not rows or rows[0]["hero_id"] not in self.heroes:
                raise KeyError(hero_id)
            if len(rows) > 1:
                raise AmbiguousHeroCode("Multiple owned copies. Select an instance ID from /account/units")
            row = rows[0]
            if level is not None:
                if row["level_cap"] is not None and level > row["level_cap"]:
                    raise ValueError("Level exceeds the hero's saved level cap")
                row = db.execute("UPDATE owned_heroes SET level = ? WHERE instance_id = ? RETURNING *",
                                 (level, row["instance_id"])).fetchone()
            return self.unit_from_row(row) if by_instance else self.detail_from_row(row)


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
            if "units" in data:
                self.trace("http_response", status=status, path=self.path, unit_count=len(data["units"]))
            elif "id" in data and "code" in data:
                self.trace("http_response", status=status, instance_id=data["id"], hero_id=data["code"],
                           level=data["level"], exp=data["exp"])
            elif "heroes" in data:
                self.trace("http_response", status=status, path=self.path, hero_count=len(data["heroes"]))
            else:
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
        route = r"(?:/heroes/(?P<code>[a-zA-Z0-9_]+)|/account/units/(?P<id>[1-9][0-9]{0,18}))"
        if edit:
            route += "/level"
        match = re.fullmatch(route, self.path)
        if not match:
            self.send_json(404, {"error": "Unknown route"})
            return
        try:
            level = self.read_level() if edit else None
            # SQLite's INTEGER affinity compares the decimal path ID; no unbounded int conversion.
            by_instance = match["id"] is not None
            detail = self.server.account.detail(match["id"] or match["code"], level=level, by_instance=by_instance)
        except KeyError:
            self.send_json(404, {"error": "Unknown hero"})
        except AmbiguousHeroCode as error:
            self.send_json(409, {"error": str(error)})
        except ValueError as error:
            self.send_json(400, {"error": str(error)})
        except sqlite3.Error:
            self.send_json(500, {"error": "Could not access the local account save"})
        except UnitDataError as error:
            self.send_json(500, {"error": str(error)})
        else:
            self.send_json(200, detail)

    def do_GET(self):
        if self.path not in ("/heroes", "/account/units"):
            self.serve_detail(edit=False)
            return
        try:
            roster = self.server.account.roster(instances=self.path == "/account/units")
        except sqlite3.Error:
            self.send_json(500, {"error": "Could not access the local account save"})
        except UnitDataError as error:
            self.send_json(500, {"error": str(error)})
        else:
            self.send_json(200, roster)

    def do_PUT(self):
        self.serve_detail(edit=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    parser.add_argument("--profile", choices=PROFILES, default="legacy", help="Select the local account samples")
    parser.add_argument("--save", type=Path, help="Override the selected profile's SQLite path")
    parser.add_argument("--port", type=int, default=8765)
    parser.add_argument("--trace-peer", action="store_true", help="Report Windows loopback peer PID and response")
    args = parser.parse_args()
    with ThreadingHTTPServer(("127.0.0.1", args.port), HeroHandler) as server:
        server.trace_peer = args.trace_peer
        save = args.save or ROOT / "local" / PROFILES[args.profile][1]
        try:
            server.account = HeroAccount(args.gameres, save, args.profile)
        except ValueError as error:
            parser.exit(1, f"{error}\n")
        print(f"http://127.0.0.1:{server.server_port}", flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
