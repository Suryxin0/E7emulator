"""Check one retained build-23 adventure checkpoint against the installed game tables."""

import argparse
import copy
import hashlib
import json
import re
import tempfile
from collections import Counter
from pathlib import Path

from inspect_cached_team_exp import indexed_config_records
from inspect_hero_records import ENTRY, character_table_pattern, decode_table, select_rows
from inspect_startup_resources import read_resources


KEY = b"game.restore_battle_data\0"
STAGE = "con001"


def recover(data, *, indexed_only=False):
    """Recognise the specific truncated JSON prefix observed after an obsolete empty record."""
    _, index_end, records = indexed_config_records(data)
    for start, end, key in records.values():
        if key == KEY and data[start:start + 2] == b"j{" and data[end - 1:end] == b"\0":
            obj = json.loads(data[start + 1:end - 1])
            if obj.get("map", {}).get("enter") == STAGE:
                return obj, {"source": "indexed", "inferred_prefix": "", "json_offset": start + 1}
    if indexed_only:
        raise ValueError(f"No active {STAGE} battle checkpoint in the settings index")

    # Never join the tail of one free range to bytes belonging to a live settings entry.
    previous = index_end
    found = []
    for offset, record_end in sorted([(o, e) for o, (_, e, _) in records.items()] + [(len(data), len(data))]):
        for match in re.finditer(re.escape(KEY + b'j[]\0eam_index":'), data[previous:offset]):
            key_at = previous + match.start()
            if key_at < previous + ENTRY.size:
                continue
            size, kind, key_size, value_size, _, _ = ENTRY.unpack_from(data, key_at - ENTRY.size)
            if (size, kind, key_size, value_size) != (ENTRY.size + len(KEY) + 4, 2, len(KEY), 4):
                continue
            start = key_at + len(KEY) + 4
            end = data.find(b"\0", start, offset)
            if end < 0:
                continue
            try:
                obj = json.loads(b'{"t' + data[start:end])
            except ValueError:
                continue
            if obj.get("map", {}).get("enter") == STAGE and obj["team_index"] == obj["team"]["team_index"]:
                found.append((obj, {"source": "unindexed_tail", "inferred_prefix": '{"t',
                                    "tail_offset": start, "tail_bytes": end - start}))
        previous = record_end
    if len(found) != 1:
        raise ValueError(f"Expected one recoverable {STAGE} checkpoint, found {len(found)}")
    return found[0]


def compare(gameres, checkpoint):
    stage = checkpoint["map"]["enter"]
    paths = {name: f"db/{name}.db".encode() for name in (
        "character_player", "level_enter_adventure", "level_stage_1_info", "level_enter_drops")}
    method_index = b"bin64/game64_bin.txt"
    archive, raw = read_resources(gameres, set(paths.values()) | {method_index})
    pattern = character_table_pattern(raw[paths["character_player"]])

    def row(table, key):
        records, _ = select_rows(decode_table(raw[paths[table]], pattern), {key.encode()})
        return records[key.encode()]

    entrance = row("level_enter_adventure", stage)
    road_id = entrance["info_id"]
    road = row("level_stage_1_info", road_id)
    drops = row("level_enter_drops", stage)
    if (archive["resource_build"] != 23 or stage != STAGE or checkpoint["fmtver"] != "1.1" or
            checkpoint["team_index"] != checkpoint["team"]["team_index"] or
            set(checkpoint["map"]["ways"]) != {road_id} or road["name"] != entrance["name"] or
            checkpoint["started_data"]["dungeon_base"][stage]["enter_id"] != stage):
        raise ValueError("Checkpoint and installed adventure metadata disagree")

    route = checkpoint["map"]["ways"][road_id]
    expected = Counter()
    for key, code in drops.items():
        slot = re.fullmatch(r"monster(\d+)", key)
        if code and slot:
            i = slot[1]
            expected[code, int(drops["lv" + i]), int(drops["grade" + i]), int(drops["power" + i])] += int(drops["count" + i])
    actual = Counter((m["code"], m["lv"], m["g"], m["p"]) for node in route for m in node["mobs"])
    if (expected != actual or int(drops["battle"]) != sum(n["type"] == "battle" for n in route)
            or int(drops["exp"]) != sum(n["exp"] for n in route)):
        raise ValueError("Encounter composition, wave count or experience differs from the installed table")

    team = checkpoint["team"]["units"]
    members = {m["unit"]["id"]: m for m in team}
    state = checkpoint["team_info"]
    layout = state["layout"]
    if (len(members) != len(team) or len({x["id"] for x in layout}) != len(layout)
            or len({x["pos"] for x in layout}) != len(layout)
            or set(state["units"]) != {str(x["id"]) for x in layout}):
        raise ValueError("Inconsistent battle participant IDs or positions")
    players = []
    for slot in layout:
        member = members[slot["id"]]
        unit = member["unit"]
        saved = state["units"][str(unit["id"])]
        if (saved["id"] != unit["id"] or saved["pos"] != member["pos"] or slot["pos"] != member["pos"]
                or saved["exp"] != unit["exp"]):
            raise ValueError("Formation, battle state and saved hero disagree")
        players.append({"slot": slot["pos"], "code": unit["code"], "grade": unit["g"], "exp": unit["exp"]})
    index = raw[method_index].decode("utf-8-sig").split("[BattleLogic]", 1)[1].split("[UNIT]", 1)[0]
    identifiers = dict(re.findall(r"(?m)^(makeLogic|loadRestoreData|exportPureLogicData): ([a-f0-9]+)\r?$", index))
    if len(identifiers) != 3:
        raise ValueError("Missing battle restore methods in build 23 index")
    return {
        "resource_build": archive["resource_build"], "format": checkpoint["fmtver"], "stage": stage, "road": road_id,
        "players": players, "other_team_codes": [m["unit"]["code"] for m in team if str(m["unit"]["id"]) not in state["units"]],
        "route": [{"id": n["id"], "type": n["type"], "enemies": len(n["mobs"]), "experience": n["exp"]} for n in route],
        "matched_monsters": [{"code": code, "level": lv, "grade": g, "power": p, "count": count}
                             for (code, lv, g, p), count in sorted(actual.items())],
        "matched_wave_count": int(drops["battle"]), "matched_total_experience": int(drops["exp"]),
        "indexed_battle_methods": identifiers,
    }


def historical_restore(checkpoint, snapshot, gameres, server):
    from lupa.lua54 import LuaRuntime
    from check_historical_hero_list import load_functions

    sources = {
        4: ("f87d58a6b6a052a159018085ebbf6b98b34f20a0", ["table.shallow_clone"]),
        169: ("63e3a76ceb7c9703fe5b66a1d93c7c19f86185c4", [
            "var_0_3.loadRestoreData", "var_0_3.getUnit", "var_0_3.setTeamRes"]),
        184: ("a17f543e078fc73f713534b628f1890d23b442a2", ["Battle.isSupportSaveFormat"]),
        194: ("55c00abb8065a1a726a1bb8a96f785d51eccd030", ["get_restore_battle"]),
    }
    runtime = LuaRuntime(register_eval=False, register_builtins=False)
    harness = Path(__file__).with_name("check_historical_battle_restore.lua")
    runtime.execute(harness.read_text(encoding="utf-8"))
    load_functions(runtime, snapshot, sources)
    # Read the format declaration from the same verified file as its comparison function.
    source = (snapshot / "184.lua").read_text(encoding="utf-8-sig")
    version, = re.findall(r'^BATTLE_SAVE_FORMAT_VER = "([\d.]+)"$', source, re.MULTILINE)
    runtime.globals().BATTLE_SAVE_FORMAT_VER = version
    def restore():
        return dict(runtime.globals().probe(runtime.table_from(checkpoint, recursive=True)).items())

    original = restore()
    report = {"snapshot": "d124cb7f5efcc483b57b376fb8bef1a8d6ad9bf6", "format": version,
              "members_restored": len(original)}
    if not server:
        return report

    from check_local_unit_instances import request, serve
    from export_hero_catalog import export_catalog

    # This isolated sample contains exactly one instance of each selected hero on each side.
    def one(rows, code):
        unit, = [row for row in rows if row["code"] == code]
        return unit

    checkpoint = copy.deepcopy(checkpoint)
    team = [member["unit"] for member in checkpoint["team"]["units"]]
    vildred = one(team, "c2007")
    cermia = one(team, "c1079")
    saved = checkpoint["team_info"]["units"][str(vildred["id"])]
    rounds = []
    with tempfile.TemporaryDirectory() as tmp:
        directory = Path(tmp)
        catalog = directory / "catalog.json"
        export_catalog(gameres, catalog)
        with serve(gameres, directory / "battle-test.sqlite", "main", server=server, catalog=catalog) as port:
            local_id = one(request(port, "/account/units")["units"], "c2007")["id"]
            for level, patch_resume in ((59, False), (59, True), (58, True)):
                request(port, f"/account/units/{local_id}/level", level)
                roster = request(port, "/account/units")["units"]
                local = one(roster, "c2007")
                control = one(roster, "c1079")
                vildred["exp"] = local["exp"]
                if patch_resume:
                    saved["exp"] = local["exp"]
                after = restore()
                expected = local["exp"] if patch_resume else original[vildred["id"]]
                if (after[vildred["id"]] != expected or after[cermia["id"]] != control["exp"]
                        or after[cermia["id"]] != original[cermia["id"]] or control["level"] != 60):
                    raise ValueError("Restored experience differs from the expected battle state")
                rounds.append({"local_level": level, "team_exp": vildred["exp"], "resume_exp": saved["exp"],
                               "restored_exp": after[vildred["id"]], "control_restored_exp": after[cermia["id"]]})
    report["local_roster_rounds"] = rounds
    return report


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("config", type=Path, help="Retained STOVE config.db or a byte-identical copy")
    parser.add_argument("gameres", type=Path)
    parser.add_argument("--indexed-only", action="store_true", help="Accept only a currently indexed checkpoint")
    parser.add_argument("--lua-source", type=Path, help="Also exercise the pinned 2023 restore functions")
    parser.add_argument("--server", type=Path, help="With --lua-source, compare C# roster EXP in a temporary save")
    args = parser.parse_args()
    if args.server and not args.lua_source:
        parser.error("--server needs --lua-source")
    try:
        data = args.config.read_bytes()
        checkpoint, origin = recover(data, indexed_only=args.indexed_only)
        result = {"source_sha256": hashlib.sha256(data).hexdigest(), **origin, **compare(args.gameres, checkpoint)}
        if args.lua_source:
            server = args.server.resolve() if args.server else None
            result["historical_restore"] = historical_restore(checkpoint, args.lua_source, args.gameres, server)
    except (OSError, ValueError, KeyError, TypeError) as error:
        parser.exit(1, f"{error}\n")
    print(json.dumps(result, indent=2))
