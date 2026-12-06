"""Compare C# save updates with a single isolated 2023 Lua hero list (development test)."""

import argparse
import hashlib
import json
import re
import tempfile
from pathlib import Path

from lupa.lua54 import LuaRuntime

from check_local_unit_instances import request, serve
from export_hero_catalog import export_catalog


# Git blob IDs from teslabyte/Epic_Seven_LuaJit at d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6.
SOURCES = {
    4: ("f87d58a6b6a052a159018085ebbf6b98b34f20a0", ["table.shallow_clone"]),
    46: ("e6d6984af65939f0bd35e0eda72ed226b85fd880", [
        "Account.addUnitsByUnitInfos", "Account.getUnit", "Account.getUnits",
        "Account.updateUnitByInfo", "Account.onUpdateUnitLevel", "Account.updateUnitSummaryData",
    ]),
    158: ("3d67e7f7b5c38af95f3e47ba9acd3a4ddebccc91", [
        "var_0_6", "var_0_0.create", "var_0_0.makeInstData", "var_0_0.getLv",
        "var_0_0.getMaxLevel", "var_0_0.getGrade", "var_0_0.getBaseGrade", "var_0_0.getNextExp",
        "var_0_0.updateLevel", "var_0_0.isSummon", "var_0_0.isDead", "var_0_0.getUID", "var_0_0.updateHPInfo",
    ]),
    334: ("af54cb192e127d90df947a1e9fe1715f691f73a3", ["UnitMain.createUnitList"]),
}


def load_functions(runtime, directory, sources=SOURCES):
    for number, (digest, methods) in sources.items():
        raw = (directory / f"{number}.lua").read_bytes()
        if hashlib.sha1(f"blob {len(raw)}\0".encode() + raw).hexdigest() != digest:
            raise ValueError(f"Unexpected public snapshot file: {number}.lua")
        source = raw.decode().replace("\r\n", "\n")
        bodies = []
        for method in methods:
            match = re.search(r"^(?:local )?function " + re.escape(method) + r"\(.*?^end[ \t]*$",
                              source, re.MULTILINE | re.DOTALL)
            if not match:
                raise ValueError(f"Missing {method} in {number}.lua")
            bodies.append((match.start(), match[0]))
        runtime.execute("\n".join(body for _, body in sorted(bodies)))


def instance_fields(row):
    return {k: row[k] for k in ("id", "code", "g", "exp")}


def check(server, gameres, snapshot, directory):
    catalog_path = directory / "catalog.json"
    export_catalog(gameres, catalog_path)
    catalog = json.loads(catalog_path.read_bytes())
    runtime = LuaRuntime()
    lua = runtime.globals()
    lua.catalog = runtime.table_from(catalog, recursive=True)
    runtime.execute(Path(__file__).with_suffix(".lua").read_text(encoding="utf-8"))
    load_functions(runtime, snapshot)

    with serve(gameres, directory / "test.sqlite", "main", server=server, catalog=catalog_path) as port:
        initial = request(port, "/account/units")["units"]
        ids = {row["code"]: row["id"] for row in initial}
        vildred, cermia = ids["c2007"], ids["c1079"]
        path = f"/account/units/{vildred}"
        request(port, path + "/level", 59)
        roster = request(port, "/account/units")["units"]
        lua.seedSummary(vildred, 60)
        lua.ingest(runtime.table_from([instance_fields(r) for r in roster], recursive=True))

        observations = []

        def record(stage, expected):
            saved = request(port, path)["level"]
            listed, cap, summary, same_object = lua.listReading(vildred)
            control_level, control_cap, _, control_identity = lua.listReading(cermia)
            assert (saved, listed, summary) == expected, stage
            assert (cap, control_level, control_cap) == (60, 60, 60) and same_object and control_identity
            observations.append({"stage": stage, "server_level": saved, "vildred_list_level": listed,
                                 "vildred_summary": summary, "cermia_list_level": control_level,
                                 "list_uses_account_object": bool(same_object)})

        lua.openList()
        record("initial_roster_with_stale_summary_60", (59, 59, 59))
        updated = request(port, path + "/level", 58)
        lua.openList()
        record("reopen_after_server_only_change", (58, 59, 59))
        lua.seedSummary(vildred, 60)
        lua.openList()
        record("reopen_after_summary_only_change", (58, 59, 60))
        lua.applyUpdate(runtime.table_from(instance_fields(updated)))
        record("same_list_after_instance_update", (58, 58, 58))
    return {"resource_build": catalog["resource_build"], "rounds": observations}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("server", type=Path, help="Published E7.Server.exe")
    parser.add_argument("gameres", type=Path)
    parser.add_argument("snapshot", type=Path, help="Directory containing the pinned numbered Lua files")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        result = check(args.server.resolve(), args.gameres, args.snapshot, Path(temp))
    print(json.dumps(result, indent=2))
