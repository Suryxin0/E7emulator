"""Export value-free response skeletons for the observed STOVE login chain."""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

try:
    import lz4.block
    import msgpack
except ImportError:
    local_packages = Path(__file__).resolve().parents[1] / "local" / "analysis-tools" / "site-packages"
    sys.path.insert(0, str(local_packages))
    import lz4.block
    import msgpack

from check_gateway_lengths import HalfStream, RESPONSE_HEADER, read_request_mask, reassemble, unmask


FIELDS = (
    "tcp.stream", "tcp.dstport", "tcp.seq", "tcp.len", "tcp.flags.syn",
    "tcp.flags.fin", "tcp.payload",
)

ACCOUNT_NESTED_DEFAULTS = {
    "conditions": {"groups": dict},
    "pet_slots": {"gacha_free": int},
}


def empty_value(value):
    if value is None:
        return None
    if isinstance(value, bool):
        return False
    if isinstance(value, int):
        return 0
    if isinstance(value, float):
        return 0.0
    if isinstance(value, str):
        return ""
    if isinstance(value, list):
        return []
    if isinstance(value, dict):
        return {}
    raise TypeError(f"Unsupported MessagePack shape value: {type(value).__name__}")


def decode_message(direction, stream, mask):
    decoded = unmask(stream[1:], stream[0], mask)
    payload_size = int.from_bytes(decoded[:3], "big")
    body = decoded[3:]
    if payload_size != len(body):
        raise ValueError("TCPRequest payload length does not match the stream.")

    if direction == "S2C":
        if len(body) < RESPONSE_HEADER.size:
            raise ValueError("TCPRequest response is shorter than its LZ4 header.")
        raw_size, packed_size = RESPONSE_HEADER.unpack_from(body)
        block = body[RESPONSE_HEADER.size:]
        if len(block) != packed_size:
            raise ValueError("TCPRequest response compressed size is inconsistent.")
        body = lz4.block.decompress(block, uncompressed_size=raw_size)
        if len(body) != raw_size:
            raise ValueError("TCPRequest response decompressed size is inconsistent.")

    result = msgpack.unpackb(body, raw=False, strict_map_key=False)
    if not isinstance(result, dict):
        raise ValueError("Expected a MessagePack map.")
    return result


def captured_messages(tshark, capture, executable):
    command = [
        str(tshark), "-n", "-2", "-r", str(capture), "-o",
        "tcp.relative_sequence_numbers:TRUE", "-Y", "tcp.port == 3333", "-T", "fields",
    ]
    for field in FIELDS:
        command.extend(["-e", field])

    mask = read_request_mask(executable)
    streams = defaultdict(HalfStream)
    fragments = defaultdict(list)
    for line in subprocess.check_output(command, text=True).splitlines():
        stream_id, port, sequence, size, syn, fin, payload = line.split("\t")
        direction = "C2S" if port == "3333" else "S2C"
        data = bytes.fromhex(payload.replace(":", ""))
        relative_sequence = int(sequence)
        has_syn = syn in ("1", "True")
        streams[(direction, stream_id)].observe(
            relative_sequence, int(size), data, has_syn, fin in ("1", "True")
        )
        if data:
            fragments[(direction, stream_id)].append(
                (relative_sequence + int(has_syn) - 1, data)
            )

    messages = []
    stream_ids = sorted({stream_id for _, stream_id in streams}, key=int)
    for stream_id in stream_ids:
        pair = {}
        for direction in ("C2S", "S2C"):
            half_stream = streams.get((direction, stream_id))
            if half_stream is None or half_stream.opening() is None:
                continue
            wire = reassemble(fragments[(direction, stream_id)])
            pair[direction] = decode_message(direction, wire, mask)

        request = pair.get("C2S")
        response = pair.get("S2C")
        if isinstance(request, dict) and isinstance(response, dict):
            messages.append((request, response))
    return messages


def require_success_login_response(messages):
    for request, response in messages:
        params = request.get("params")
        account_data = response.get("account_data")
        if (
            request.get("cmd") == "login_t1"
            and isinstance(params, dict)
            and "launch" in params
            and response.get("res") == "ok"
            and isinstance(account_data, dict)
        ):
            return response
    raise ValueError("No successful second-stage login_t1 response was found.")


def require_success_character_response(messages):
    for request, response in messages:
        profile = response.get("response")
        if (
            request.get("cmd") == "stove_req_get_character"
            and response.get("res") == "ok"
            and isinstance(profile, dict)
            and profile.get("return_code") == 0
            and isinstance(profile.get("character_info_list"), list)
        ):
            return profile
    raise ValueError("No successful stove_req_get_character response was found.")


def require_lobby_response(messages):
    for request, response in messages:
        if request.get("cmd") == "lobby_update" and response.get("res") == "ok":
            return response
    raise ValueError("No successful lobby_update response was found.")


def write_defaults(path, value, nested_defaults=None):
    defaults = {str(key): empty_value(item) for key, item in value.items()}
    for key, field_types in (nested_defaults or {}).items():
        record = value.get(key)
        if not isinstance(record, dict):
            raise ValueError(f"Expected {key} to be a map.")
        for field, expected_type in field_types.items():
            field_value = record.get(field)
            if type(field_value) is not expected_type:
                raise ValueError(f"Expected {key}.{field} to have type {expected_type.__name__}.")
            defaults[key][field] = empty_value(field_value)
    path.write_text(json.dumps(defaults, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def write_character_defaults(path, value):
    defaults = {}
    for key, item in value.items():
        if key == "character_info_list" and item:
            first_profile = item[0]
            if not isinstance(first_profile, dict):
                raise ValueError("Expected character_info_list entries to be maps.")
            defaults[key] = [{field: empty_value(field_value) for field, field_value in first_profile.items()}]
        else:
            defaults[key] = empty_value(item)
    path.write_text(json.dumps(defaults, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tshark", type=Path, required=True)
    parser.add_argument("--capture", type=Path, required=True)
    parser.add_argument("--executable", type=Path, required=True)
    parser.add_argument("--output-dir", type=Path, required=True)
    args = parser.parse_args()

    messages = captured_messages(args.tshark, args.capture, args.executable)
    character_response = require_success_character_response(messages)
    login_response = require_success_login_response(messages)
    lobby_response = require_lobby_response(messages)
    account_data = login_response["account_data"]
    args.output_dir.mkdir(parents=True, exist_ok=True)
    account_path = args.output_dir / "stove-login-account-data-build28.json"
    lobby_path = args.output_dir / "stove-lobby-update-build28.json"
    character_path = args.output_dir / "stove-character-response-build28.json"
    write_character_defaults(character_path, character_response)
    write_defaults(account_path, account_data, ACCOUNT_NESTED_DEFAULTS)
    write_defaults(lobby_path, lobby_response)
    print(f"Exported {len(character_response)} character-response fields to {character_path}")
    print(f"Exported {len(account_data)} account fields to {account_path}")
    print(f"Exported {len(lobby_response)} lobby response fields to {lobby_path}")
    print("Captured values were replaced by type-compatible empty defaults.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
