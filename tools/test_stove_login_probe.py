"""Exercise the compiled STOVE login probe over its real TCPRequest listener."""

from __future__ import annotations

import argparse
import queue
import struct
import subprocess
import sys
import threading
import time
from datetime import datetime, timezone
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
LOCAL_PACKAGES = ROOT / "local" / "analysis-tools" / "site-packages"
if LOCAL_PACKAGES.exists():
    sys.path.insert(0, str(LOCAL_PACKAGES))

import lz4.block
import msgpack


def receive_exact(sock, size: int) -> bytes:
    chunks = bytearray()
    while len(chunks) < size:
        chunk = sock.recv(size - len(chunks))
        if not chunk:
            raise EOFError("The STOVE probe closed the connection before completing a response.")
        chunks.extend(chunk)
    return bytes(chunks)


def request(port: int, command: str, params: dict) -> dict:
    import socket

    message = msgpack.packb(
        {"cmd": command, "params": params, "path": f"/api/{command}"},
        use_bin_type=True,
    )
    if len(message) > 0xFF_FFFF:
        raise ValueError("The test request exceeds the TCPRequest envelope limit.")

    with socket.create_connection(("127.0.0.1", port), timeout=5) as connection:
        connection.sendall(b"\0" + len(message).to_bytes(3, "big") + message)
        header = receive_exact(connection, 4)
        payload_size = int.from_bytes(header[1:], "big")
        payload = receive_exact(connection, payload_size)

    if len(payload) < 8:
        raise ValueError(f"{command} returned a truncated TCPRequest response.")
    raw_size, packed_size = struct.unpack_from("<II", payload)
    block = payload[8:]
    if packed_size != len(block):
        raise ValueError(f"{command} returned an inconsistent compressed size.")
    unpacked = lz4.block.decompress(block, uncompressed_size=raw_size)
    if len(unpacked) != raw_size:
        raise ValueError(f"{command} returned an inconsistent uncompressed size.")
    response = msgpack.unpackb(unpacked, raw=False, strict_map_key=False)
    if not isinstance(response, dict):
        raise ValueError(f"{command} did not return a MessagePack map.")
    return response


def wait_until_listening(process: subprocess.Popen[str], lines: queue.Queue[str]) -> list[str]:
    observed = []
    deadline = time.monotonic() + 10
    while time.monotonic() < deadline:
        if process.poll() is not None:
            raise RuntimeError("The STOVE probe exited before listening. " + "".join(observed))
        try:
            line = lines.get(timeout=0.2)
        except queue.Empty:
            continue
        observed.append(line)
        if "STOVE probe listening on 127.0.0.1:3333" in line:
            return observed
    raise TimeoutError("The STOVE probe did not start listening within 10 seconds.")


def check_success(response: dict, expected_field: str) -> None:
    if response.get("res") != "ok" or expected_field not in response:
        raise AssertionError(f"Response is missing success or {expected_field!r}.")


def run(server_dll: Path, client: Path, dotnet: str) -> None:
    process = subprocess.Popen(
        [dotnet, str(server_dll), "--stove-login-preflight", str(client)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    lines: queue.Queue[str] = queue.Queue()
    observed_lines: list[str] = []

    def collect_output() -> None:
        assert process.stdout is not None
        for line in process.stdout:
            observed_lines.append(line)
            lines.put(line)

    reader = threading.Thread(target=collect_output, daemon=True)
    reader.start()
    try:
        wait_until_listening(process, lines)
        cases = [
            ("stove_req_get_character", {}, "response"),
            ("login_t1", {}, "cookie"),
            ("login_t1", {"launch": 1}, "account_data"),
            ("stove_gs", {}, "res"),
            ("lobby_update", {}, "notice_banners"),
            ("save_config_datas", {}, "res"),
            ("update_account_growth_index_score", {}, "reward_info"),
            ("get_contents_data", {"caller": "integration-check"}, "caller"),
            ("market_episode_integrated", {"tab": "integration-check"}, "tab"),
            ("update_condition_list", {}, "conditions"),
        ]

        responses = {}
        for command, params, expected_field in cases:
            response = request(3333, command, params)
            check_success(response, expected_field)
            responses[command, expected_field] = response
            if expected_field in params and response[expected_field] != params[expected_field]:
                raise AssertionError(f"{command} did not preserve {expected_field}.")

        account = responses["login_t1", "account_data"]["account_data"]
        lobby = responses["lobby_update", "notice_banners"]
        profile = responses["stove_req_get_character", "response"]["response"]
        if len(account) != 134 or account.get("main_unit") != 1001:
            raise AssertionError("The local account response does not contain the expected 134 fields and hero.")
        if account.get("tutorial_list") != {"init": 7}:
            raise AssertionError("The lobby account fixture must carry its completed introduction state.")
        if account.get("conditions") != {"groups": {}}:
            raise AssertionError("The local account must initialize its empty condition groups map.")
        pet_free_count = account.get("pet_slots", {}).get("gacha_free")
        if type(pet_free_count) is not int or pet_free_count != 0:
            raise AssertionError("The local account must initialize its pet draw counter to an integer zero.")
        if len(lobby) != 29:
            raise AssertionError("The lobby response does not match the observed 29-field shape.")
        expected_teams = {"12": [[account["main_unit"]], 0]}
        if account.get("teams") != expected_teams or lobby.get("teams") != expected_teams:
            raise AssertionError("The local account and lobby must carry the same one-unit team.")
        if str(account["main_unit"]) not in account["units"] or (account["max_team"], account["max_table"]) != (2, 8):
            raise AssertionError("The local team must reference an owned unit and have the expected capacities.")
        clock = account["server_time"]
        login_time = clock["login_time_now"]
        weekly_reset = clock["this_week_thursday12kst"]
        weekly_date = datetime.fromtimestamp(weekly_reset, timezone.utc)
        month = clock["server_time_month"]
        if (
            len(clock) != 7
            or abs(time.time() - login_time) > 30
            or clock["server_time_zone"] != "+00:00"
            or clock["server_boundary_hour"] != 3
            or (login_time - clock["primal_time"]) // 86400 + 1 != clock["today_day_id"]
            or account["last_login_day_id"] != clock["today_day_id"]
            or not month["start_time"] <= login_time <= month["end_time"]
            or not 0 <= login_time - weekly_reset < 7 * 86400
            or (weekly_date.weekday(), weekly_date.hour) != (3, 3)
        ):
            raise AssertionError("The local account clock has inconsistent day, week, or month values.")
        if profile.get("world_id") != "world_eu" or profile.get("nickname_no") != 1:
            raise AssertionError("The profile response does not contain the local STOVE profile fields.")
        character_info = profile.get("character_info_list")
        if (
            not isinstance(character_info, list)
            or len(character_info) != 1
            or character_info[0].get("nickname") != "E7Local"
            or character_info[0].get("nickname_no") != 1
            or character_info[0].get("world_id") != "world_eu"
        ):
            raise AssertionError("The profile response does not match the local character-info shape.")
        print(f"PASS {len(cases)} TCP/3333 requests across the local login-to-lobby probe")
        print("PASS account clock, one-unit team, and startup response schemas")
    finally:
        process.terminate()
        try:
            process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait(timeout=5)
        reader.join(timeout=2)
        for line in observed_lines:
            print(line.rstrip())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--server-dll",
        type=Path,
        default=ROOT / "src" / "E7.Server" / "bin" / "Release" / "net10.0" / "E7.Server.dll",
    )
    parser.add_argument(
        "--client",
        type=Path,
        default=ROOT / "local" / "client-snapshots" / "STOVE-PC-1.0.1031.0-local54-res23" / "game" / "EpicSeven.exe",
    )
    parser.add_argument("--dotnet", default="dotnet")
    args = parser.parse_args()
    if not args.server_dll.is_file():
        parser.error(f"Server DLL not found: {args.server_dll}")
    if not args.client.is_file():
        parser.error(f"Pinned client executable not found: {args.client}")
    run(args.server_dll.resolve(), args.client.resolve(), args.dotnet)
