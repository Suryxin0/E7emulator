"""Check a candidate four-byte envelope against complete TCP/3333 half-streams."""

import argparse
import subprocess
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path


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
    for (direction, prefix), samples in sorted(groups.items()):
        if len({size for _, _, size in samples}) < 2:
            continue
        reference, *held_out = sorted(samples)
        stream, word, size = reference
        mask = word ^ (size - 4)
        matches = sum((word ^ mask) == size - 4 for _, word, size in held_out)
        print(f"  {direction} prefix={prefix.hex()} reference={stream} mask={mask:#06x} "
              f"held-out={matches}/{len(held_out)}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tshark", default="tshark")
    parser.add_argument("captures", type=Path, nargs="+")
    args = parser.parse_args()
    for capture in args.captures:
        report(args.tshark, capture)
