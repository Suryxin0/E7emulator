"""Check TCP/3333 framing against saved PCAPs or CONNECT capture directories."""

import argparse
import base64
import json
import subprocess
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from hashlib import file_digest
from pathlib import Path
from struct import Struct


FRAME_V1_HEADER = Struct("<IH")
STOVE_MASK_OFFSETS = {
    "09ca7b4b14863eb98d6e3c0f1650f27d89cc2401ed73e6c744abe7d859cac275": 0x20A8600,  # 1.0.1031.0
    "a44a49539a79f0ef05586d6fbc0eac166ff3f8cff8a223464c57a5ff8353fb98": 0x20C4C00,  # 1.0.1053.0
}
REQUEST_MASK_SIZE = 256
RESPONSE_HEADER = Struct("<II")
MAX_DECOMPRESSED_RESPONSE = 64 * 1024 * 1024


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


def report(tshark, capture, request_mask=None, check_payload_shape=False):
    fields = ("tcp.stream", "tcp.dstport", "tcp.seq", "tcp.len", "tcp.flags.syn",
              "tcp.flags.fin", "tcp.payload")
    args = [tshark, "-n", "-2", "-r", str(capture), "-o", "tcp.relative_sequence_numbers:TRUE",
            "-Y", "tcp.port == 3333", "-T", "fields"]
    for name in fields:
        args.extend(["-e", name])
    flows = defaultdict(HalfStream)
    fragments = defaultdict(list)
    for line in subprocess.check_output(args, text=True).splitlines():
        stream, port, seq, size, syn, fin, payload = line.split("\t")
        direction = "C2S" if port == "3333" else "S2C"
        data = bytes.fromhex(payload.replace(":", ""))
        is_syn = syn in ("1", "True")
        seq = int(seq)
        flows[(direction, stream)].observe(seq, int(size), data, is_syn, fin in ("1", "True"))
        if check_payload_shape and data:
            fragments[(direction, stream)].append((seq + is_syn - 1, data))
    groups = defaultdict(list)
    payloads = []
    for (direction, stream), flow in flows.items():
        opening = flow.opening()
        if opening is not None:
            prefix, word, size = opening
            groups[(direction, prefix)].append((int(stream), word, size))
            if check_payload_shape:
                payloads.append((direction, reassemble(fragments[(direction, stream)])))

    complete = sum(map(len, groups.values()))
    print(f"{capture.name}: {complete}/{len(flows)} complete half-streams with a four-byte opening")
    report_length_groups(groups)
    if request_mask is not None:
        report_native_envelope(groups, request_mask)
    if check_payload_shape:
        report_payload_shapes(payloads, request_mask)


def report_length_groups(groups):
    for (direction, prefix), samples in sorted(groups.items()):
        samples = [sample for sample in samples if sample[2] <= 4 + 0xFFFF]
        if len({size for _, _, size in samples}) < 2:
            continue
        reference, *held_out = sorted(samples)
        stream, word, size = reference
        mask = word ^ (size - 4)
        matches = sum((word ^ mask) == size - 4 for _, word, size in held_out)
        print(f"  {direction} prefix={prefix.hex()} reference={stream} mask={mask:#06x} "
              f"held-out={matches}/{len(held_out)}")


def read_request_mask(executable):
    with executable.open("rb") as handle:
        offset = STOVE_MASK_OFFSETS.get(file_digest(handle, "sha256").hexdigest())
        if offset is None:
            raise ValueError("Expected a verified STOVE 1.0.1031.0 or 1.0.1053.0 executable")
        handle.seek(offset)
        return handle.read(REQUEST_MASK_SIZE)


def unmask(data, seed, mask):
    if seed == 0:
        return data
    return bytes(value ^ mask[(seed + index) % REQUEST_MASK_SIZE] for index, value in enumerate(data))


def report_native_envelope(groups, mask):
    tested = Counter()
    matches = Counter()
    v2_client_matches = 0
    for (direction, prefix), samples in groups.items():
        seed = prefix[0]
        for _, word, size in samples:
            encoded_length = prefix[1:] + word.to_bytes(2, "big")
            length = int.from_bytes(unmask(encoded_length, seed, mask), "big")
            tested[direction] += 1
            if length + 4 == size:
                matches[direction] += 1
                if direction == "C2S" and seed == (length + 1 + length // 255) % 256:
                    v2_client_matches += 1

    for direction in ("C2S", "S2C"):
        print(f"  {direction} native TCPRequest envelope lengths: {matches[direction]}/{tested[direction]}")
    print(f"  C2S lengths with the TCPRequestV2 seed: {v2_client_matches}/{tested['C2S']}")


def reassemble(fragments):
    stream = bytearray()
    for offset, segment in sorted(fragments):
        overlap = min(len(stream) - offset, len(segment))
        if offset < 0 or overlap < 0 or stream[offset:offset + overlap] != segment[:overlap]:
            raise ValueError("TCP payload coverage has a gap or conflicting bytes")
        stream.extend(segment[overlap:])
    return stream


def report_payload_shapes(payloads, mask):
    import lz4.block
    import msgpack

    tested = Counter()
    maps = Counter()
    for direction, stream in payloads:
        tested[direction] += 1
        decoded = unmask(stream[1:], stream[0], mask)
        body = decoded[3:]
        if len(body) != int.from_bytes(decoded[:3], "big"):
            continue

        try:
            if direction == "S2C":
                if len(body) < RESPONSE_HEADER.size:
                    continue
                raw_size, packed_size = RESPONSE_HEADER.unpack_from(body)
                block = body[RESPONSE_HEADER.size:]
                if len(block) != packed_size or not 0 < raw_size <= MAX_DECOMPRESSED_RESPONSE:
                    continue
                body = lz4.block.decompress(block, uncompressed_size=raw_size)
                if len(body) != raw_size:
                    continue
            value = msgpack.unpackb(body, raw=True, strict_map_key=False)
        except (ValueError, TypeError, msgpack.UnpackException, lz4.block.LZ4BlockError):
            continue
        maps[direction] += isinstance(value, dict)

    print(f"  C2S whole MessagePack maps: {maps['C2S']}/{tested['C2S']}")
    print(f"  S2C whole MessagePack maps after LZ4: {maps['S2C']}/{tested['S2C']}")


def has_complete_frame_v1_candidate(data):
    for offset in range(len(data) - 29):
        size, kind = FRAME_V1_HEADER.unpack_from(data, offset)
        if kind in (4, 5) and 26 <= size <= min(0xFFFFFF, len(data) - offset - 4):
            return True
    return False


def report_connect_capture(directory, request_mask=None, check_payload_shape=False):
    groups = defaultdict(list)
    verified = defaultdict(int)
    candidates = defaultdict(int)
    payloads = []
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
            if len(data) >= 4:
                groups[(direction.upper(), data[:2])].append(
                    (log_path.stem, int.from_bytes(data[2:4], "big"), len(data))
                )
                if check_payload_shape:
                    payloads.append((direction.upper(), data))

    print(f"{directory.name}: {sum(verified.values())} verified TCP/3333 half-streams")
    for direction in ("c2s", "s2c"):
        print(f"  {direction.upper()} complete bare FRAME-V1 header/length candidates (any offset): "
              f"{candidates[direction]}/{verified[direction]} half-streams")
    report_length_groups(groups)
    if request_mask is not None:
        report_native_envelope(groups, request_mask)
    if check_payload_shape:
        report_payload_shapes(payloads, request_mask)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tshark", default="tshark")
    parser.add_argument("--stove-executable", type=Path, help="Verify native envelope lengths using a verified STOVE build")
    parser.add_argument("--payload-shape", action="store_true", help="Count decoded MessagePack maps (requires lz4 and msgpack)")
    parser.add_argument("captures", type=Path, nargs="+", help="PCAP files or CONNECT capture directories")
    args = parser.parse_args()
    if args.payload_shape:
        if args.stove_executable is None:
            parser.error("--payload-shape requires --stove-executable")
        try:
            import lz4.block
            import msgpack
        except ImportError:
            parser.error("--payload-shape requires the lz4 and msgpack packages")
    request_mask = None
    if args.stove_executable is not None:
        try:
            request_mask = read_request_mask(args.stove_executable)
        except (OSError, ValueError) as error:
            parser.error(str(error))
    for capture in args.captures:
        if capture.is_dir():
            report_connect_capture(capture, request_mask, args.payload_shape)
        else:
            report(args.tshark, capture, request_mask, args.payload_shape)
