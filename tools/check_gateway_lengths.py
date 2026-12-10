"""Check TCP/3333 framing against saved PCAPs or CONNECT capture directories."""

import argparse
import base64
import json
import subprocess
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from struct import Struct


FRAME_V1_HEADER = Struct("<IH")


@dataclass
class HalfStream:
    ranges: list[tuple[int, int]] = field(default_factory=list)
    header: dict[int, int] = field(default_factory=dict)
    fin: int | None = None
    syn: bool = False
    invalid: bool = False

    def observe(self, seq, size, payload, syn, fin):
        self.syn |= syn and seq == 0
        start = seq + int(syn)
        end = start + size
        if fin:
            self.invalid |= self.fin is not None and self.fin != end
            self.fin = end
        if size:
            self.invalid |= len(payload) != size
            self.ranges.append((start, end))
            for pos in range(max(start, 1), min(end, 5)):
                if pos - start < len(payload):
                    value = payload[pos - start]
                    self.invalid |= self.header.setdefault(pos, value) != value

    def opening(self):
        if self.invalid or not self.syn or self.fin is None or len(self.header) != 4:
            return None
        cursor = 1
        for start, end in sorted(self.ranges):
            if start > cursor:
                return None
            cursor = max(cursor, end)
        if cursor != self.fin:
            return None
        header = bytes(self.header[pos] for pos in range(1, 5))
        return header[:2], int.from_bytes(header[2:], "big"), self.fin - 1


def report(tshark, capture):
    fields = ("tcp.stream", "tcp.dstport", "tcp.seq", "tcp.len", "tcp.flags.syn",
              "tcp.flags.fin", "tcp.payload")
    args = [tshark, "-n", "-2", "-r", str(capture), "-o", "tcp.relative_sequence_numbers:TRUE",
            "-Y", "tcp.port == 3333", "-T", "fields"]
    for name in fields:
        args.extend(["-e", name])
    flows = defaultdict(HalfStream)
    for line in subprocess.check_output(args, text=True).splitlines():
        stream, port, seq, size, syn, fin, payload = line.split("\t")
        direction = "C2S" if port == "3333" else "S2C"
        flows[(direction, stream)].observe(int(seq), int(size), bytes.fromhex(payload.replace(":", "")),
                                         syn in ("1", "True"), fin in ("1", "True"))
    groups = defaultdict(list)
    for (direction, stream), flow in flows.items():
        opening = flow.opening()
        if opening is not None:
            prefix, word, size = opening
            groups[(direction, prefix)].append((int(stream), word, size))

    complete = sum(map(len, groups.values()))
    print(f"{capture.name}: {complete}/{len(flows)} complete half-streams with a four-byte opening")
    report_length_groups(groups)


def report_length_groups(groups):
    for (direction, prefix), samples in sorted(groups.items()):
        if len({size for _, _, size in samples}) < 2:
            continue
        reference, *held_out = sorted(samples)
        stream, word, size = reference
        mask = word ^ (size - 4)
        matches = sum((word ^ mask) == size - 4 for _, word, size in held_out)
        print(f"  {direction} prefix={prefix.hex()} reference={stream} mask={mask:#06x} "
              f"held-out={matches}/{len(held_out)}")


def has_complete_frame_v1_candidate(data):
    for offset in range(len(data) - 29):
        size, kind = FRAME_V1_HEADER.unpack_from(data, offset)
        if kind in (4, 5) and 26 <= size <= min(0xFFFFFF, len(data) - offset - 4):
            return True
    return False


def report_connect_capture(directory):
    groups = defaultdict(list)
    verified = defaultdict(int)
    candidates = defaultdict(int)
    for log_path in sorted(directory.glob("stream*.jsonl")):
        events = [json.loads(line) for line in log_path.read_text(encoding="utf-8").splitlines()]
        connection = next((event for event in events if event["event"] == "connected"), None)
        if connection is None or connection["port"] != 3333:
            continue
        if events[-1]["event"] != "closed" or any(event["event"] == "pump_error" for event in events):
            print(f"  {log_path.stem}: skipped incomplete connection")
            continue

        for direction in ("c2s", "s2c"):
            data = log_path.with_suffix(f".{direction}.bin").read_bytes()
            logged_data = b"".join(
                base64.b64decode(event["data_b64"], validate=True)
                for event in events
                if event["event"] == "data" and event["direction"] == direction
            )
            if data != logged_data:
                raise ValueError(f"{log_path.stem}: {direction} data disagrees with the event log")

            verified[direction] += 1
            candidates[direction] += has_complete_frame_v1_candidate(data)
            if 4 <= len(data) <= 4 + 0xFFFF:
                groups[(direction.upper(), data[:2])].append(
                    (log_path.stem, int.from_bytes(data[2:4], "big"), len(data))
                )

    print(f"{directory.name}: {sum(verified.values())} verified TCP/3333 half-streams")
    for direction in ("c2s", "s2c"):
        print(f"  {direction.upper()} complete bare FRAME-V1 header/length candidates (any offset): "
              f"{candidates[direction]}/{verified[direction]} half-streams")
    report_length_groups(groups)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tshark", default="tshark")
    parser.add_argument("captures", type=Path, nargs="+", help="PCAP files or CONNECT capture directories")
    args = parser.parse_args()
    for capture in args.captures:
        if capture.is_dir():
            report_connect_capture(capture)
        else:
            report(args.tshark, capture)
