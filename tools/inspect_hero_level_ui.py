"""Inspect the equipment page's level sprites and the UNIT method index in installed resources."""

import argparse
import hashlib
import json
import re
import struct
from pathlib import Path

from inspect_startup_resources import read_resources


LAYOUT = b"wnd/unit_detail.csb"
INDEX = b"bin64/game64_bin.txt"
LEVEL_PATH = "Layer/n_menu_equipment/left_equipment/name/n_lv"


def inspect_layout(data):
    # Field slots follow CSParseBinary_generated.h from Cocos Studio.
    def uint(pos):
        return struct.unpack_from("<I", data, pos)[0]

    def target(pos):
        return pos + uint(pos)

    def fields(table):
        vtable = table - struct.unpack_from("<i", data, table)[0]
        size = struct.unpack_from("<H", data, vtable)[0]
        offsets = struct.unpack_from(f"<{(size - 4) // 2}H", data, vtable + 4)
        return {index: table + offset for index, offset in enumerate(offsets) if offset}

    def string(table_fields, slot):
        if slot not in table_fields:
            return None
        start = target(table_fields[slot])
        end = start + 4 + uint(start)
        if end >= len(data) or data[end] != 0:
            raise ValueError("Invalid Cocos string")
        return data[start + 4:end].decode("utf-8")

    nodes = []

    def walk(node, parent):
        tree = fields(node)
        kind = string(tree, 0)
        options = fields(target(fields(target(tree[2]))[0]))
        widget = options if kind == "Node" else fields(target(options[0]))
        name = string(widget, 0)
        path = f"{parent}/{name}" if parent else name
        if path == LEVEL_PATH or path.startswith(LEVEL_PATH + "/"):
            resource = fields(target(options[1])) if kind == "Sprite" else {}
            nodes.append({
                "path": path, "type": kind, "image": string(resource, 0),
                "frame_event": string(widget, 16), "custom_property": string(widget, 17),
                "callback_type": string(widget, 18), "callback_name": string(widget, 19),
            })
        children = target(tree[1])
        for i in range(uint(children)):
            walk(target(children + 4 + 4 * i), path)

    root = fields(target(0))
    walk(target(root[3]), "")
    if not nodes:
        raise ValueError(f"Level subtree not found at {LEVEL_PATH}")
    action = fields(target(root[4])) if 4 in root else {}
    return {"equipment_level_nodes": nodes,
            "layout_timeline_count": uint(target(action[2])) if 2 in action else 0}


def inspect(gameres):
    archive, resources = read_resources(gameres, {LAYOUT, INDEX})
    section = None
    methods = {}
    wanted = {"create", "makeInstData", "bindFunctions", "bindGameDB", "clearTurnVars", "getGrade", "getUID",
              "getEXP", "getLv", "getMaxLevel", "isMaxLevel", "setExp", "updateLevel",
              "getGrowthBoostLvAndMaxLv"}
    for line in resources[INDEX].decode("utf-8-sig").splitlines():
        if line.startswith("["):
            section = line
        match = re.fullmatch(r"(\w+):\s*([0-9a-fA-F]+)", line)
        if section == "[UNIT]" and match and match[1] in wanted:
            methods[match[1]] = match[2]
    return {"resource_build": archive["resource_build"],
            "sha256": {key.decode(): hashlib.sha256(value).hexdigest() for key, value in resources.items()},
            "unit_index_entries": methods, **inspect_layout(resources[LAYOUT])}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gameres", type=Path)
    args = parser.parse_args()
    print(json.dumps(inspect(args.gameres), indent=2))
