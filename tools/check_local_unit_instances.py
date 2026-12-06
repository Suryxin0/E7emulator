"""Check migration, per-instance levels, restart and backup recovery through the loopback API."""

import argparse
import json
import shutil
import sqlite3
import subprocess
import sys
import tempfile
from contextlib import closing, contextmanager
from http.client import HTTPConnection
from pathlib import Path

from export_hero_catalog import export_catalog


ROOT = Path(__file__).resolve().parents[1]


@contextmanager
def serve(gameres, save, profile, *, server=None, catalog=None):
    command = ([str(server), "--catalog", str(catalog)] if server else
               [sys.executable, "-B", str(ROOT / "tools/serve_local_heroes.py"), str(gameres)])
    command += ["--profile", profile, "--save", str(save), "--port", "0"]
    with tempfile.TemporaryFile(mode="w+t", encoding="utf-8") as log:
        process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=log, text=True)
        try:
            address = process.stdout.readline().strip()
            if not address.startswith("http://127.0.0.1:"):
                log.seek(0)
                raise RuntimeError(f"Service did not start: {log.read()}")
            yield int(address.rsplit(":", 1)[1])
        finally:
            process.terminate()
            process.communicate(timeout=10)


def request(port, path, level=None, status=200):
    with closing(HTTPConnection("127.0.0.1", port, timeout=10)) as http:
        body = None if level is None else json.dumps({"level": level})
        http.request("GET" if body is None else "PUT", path, body, {"Content-Type": "application/json"})
        response = http.getresponse()
        payload = json.loads(response.read())
        if response.status != status:
            raise AssertionError(f"{path}: expected {status}, got {response.status}: {payload}")
        return payload


def check(gameres, temp, server=None):
    catalog = temp / "hero-catalog.json"
    if server:
        export_catalog(gameres, catalog)

    def start(save, profile):
        return serve(gameres, save, profile, server=server, catalog=catalog)

    legacy = temp / "legacy.sqlite"
    shutil.copyfile(ROOT / "examples/hero-account.sqlite", legacy)
    with closing(sqlite3.connect(legacy)) as db:
        original = db.execute("SELECT rowid, hero_id, level, level_cap, skill_enhancements "
                              "FROM owned_heroes ORDER BY rowid").fetchall()
    with start(legacy, "legacy") as port:
        assert len(request(port, "/account/units")["units"]) == len(original)
        assert request(port, "/heroes/c2113")["level"] == 49
    with closing(sqlite3.connect(legacy)) as db:
        migrated = db.execute("SELECT instance_id, hero_id, level, level_cap, skill_enhancements "
                              "FROM owned_heroes ORDER BY instance_id").fetchall()
        assert migrated == original

    save = temp / "main.sqlite"
    with start(save, "main") as port:
        initial = {row["code"]: row for row in request(port, "/account/units")["units"]}
        selected = initial["c2007"]["id"]
        cermia = initial["c1079"]
        with closing(sqlite3.connect(save)) as db, db:
            copy_id = db.execute("INSERT INTO owned_heroes (hero_id, level, level_cap, skill_enhancements) "
                                 "VALUES ('c2007', 60, 60, '{}')").lastrowid
        copy = request(port, f"/account/units/{copy_id}")
        assert copy_id != selected and cermia["level"] == copy["level"] == 60
        request(port, "/heroes/c2007/level", 40, status=409)
        for level, exp in ((59, 1275050), (58, 1180650)):
            updated = request(port, f"/account/units/{selected}/level", level)
            assert updated == {**initial["c2007"], "level": level, "exp": exp}
            expected = {selected: updated, copy_id: copy, cermia["id"]: cermia}
            assert {row["id"]: row for row in request(port, "/account/units")["units"]} == expected
    backup = temp / "backup.sqlite"
    with closing(sqlite3.connect(save)) as source, closing(sqlite3.connect(backup)) as destination:
        source.backup(destination)
    for database in (save, backup):
        with start(database, "main") as port:
            assert {row["id"]: row for row in request(port, "/account/units")["units"]} == expected, database

    if server:
        # Compare the full detail payloads, including unobserved caps and skill enhancements.
        for profile in ("legacy", "main"):
            with serve(gameres, temp / f"reference-{profile}.sqlite", profile) as reference, \
                    start(temp / f"candidate-{profile}.sqlite", profile) as candidate:
                for path in ("/heroes", "/account/units", "/heroes/c2007"):
                    assert request(candidate, path) == request(reference, path), (profile, path)
                path = "/heroes/c2007/level"
                assert request(candidate, path, 45) == request(reference, path, 45)
                if profile == "main":
                    request(candidate, path, 61, status=400)
                assert request(candidate, "/heroes") == request(reference, "/heroes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path, help="Build 23 gameres directory")
    parser.add_argument("--server", type=Path, help="Published E7.Server executable (default: Python reference)")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as directory:
        check(args.gameres, Path(directory), args.server.resolve() if args.server else None)
    print("Passed: legacy migration, per-instance levels, independent controls, restart and backup recovery.")
