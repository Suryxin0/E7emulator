"""Summarize BaseSDK and PC client module startup markers from the STOVE and Steam clients."""

import argparse
import json
import re
from datetime import datetime, timedelta, timezone
from pathlib import Path


LINE = re.compile(r"^(?P<time>[\d-]+ [\d:.]+)\s+\w+\s+\[(?P<thread>\d+)\]\s*(?P<message>.*)")
CALL = re.compile(r"(>>>|<<<) (Base_RestartAppIfNecessary(?:AsyncEx2)?|Base_GetVersion|Base_RunCallback|"
                  r"Base_Initialize(?:Ex)?|Base_GetUser|Base_SetGameProfile|Base_GetGds|Base_UnInitialize|"
                  r"APIModule_GetVersionCpp|APIModule_InitializeCpp)")
WORLD = re.compile(r"\bworld_id\s*:\s*(world_(?:kor|asia|global|eu|jpn))\b")
GAME_EXE = re.compile(r"GameExe\s*:\s*(EpicSeven(?:_Steam)?)(?:\.exe)?", re.IGNORECASE)
PLATFORM = re.compile(r"\binitParam\.platform_name\s*:\s*(Steam|STOVE)(?=\s*(?:,|$))", re.IGNORECASE)
BEIJING = timezone(timedelta(hours=8))
LAUNCH_DIAGNOSTICS = {
    "IPC Connect Failed",
    "ExecuteSync.onfinished.lambda - Please run the game using the launcher.",
    "ExecuteSync - BaseSDK is not initialized.",
}


def inspect(path):
    first_calls = {}
    profile_windows = {}
    profiles = []
    launch_diagnostics = []
    identity = {}
    with path.open(encoding="utf-8-sig", errors="replace") as log:
        for line in log:
            match = LINE.match(line)
            if not match:
                continue
            message = match["message"].strip()
            game_exe = GAME_EXE.fullmatch(message)
            if game_exe:
                identity["game_executable"] = game_exe[1]
            platform = PLATFORM.search(message)
            if platform:
                identity["init_platform"] = platform[1]
            if message in LAUNCH_DIAGNOSTICS:
                utc = datetime.fromisoformat(match["time"]).replace(tzinfo=timezone.utc)
                launch_diagnostics.append({"time": utc.astimezone(BEIJING).isoformat(timespec="milliseconds"),
                                           "message": message})
            thread = match["thread"]
            call = CALL.fullmatch(message)
            if call:
                direction, name = call.groups()
                if direction == ">>>":
                    utc = datetime.fromisoformat(match["time"]).replace(tzinfo=timezone.utc)
                    start = utc.astimezone(BEIJING).isoformat(timespec="milliseconds")
                    first_calls.setdefault(name, start)
                    if name == "Base_SetGameProfile":
                        profile_windows[thread] = {"start": start, "world_ids": []}
                elif name == "Base_SetGameProfile" and thread in profile_windows:
                    profiles.append(profile_windows.pop(thread))
            elif thread in profile_windows:
                world = WORLD.search(message)
                values = profile_windows[thread]["world_ids"]
                if world and world[1] not in values:
                    values.append(world[1])
    result = {**identity, "first_logged_calls": first_calls, "completed_profile_calls": profiles}
    if launch_diagnostics:
        result["launch_diagnostics"] = launch_diagnostics
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sdk_logs", type=Path, nargs="+")
    args = parser.parse_args()
    print(json.dumps([inspect(path) for path in args.sdk_logs], indent=2))
