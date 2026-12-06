"""Match the selected Epic Seven client's established TUN sockets to publisher names."""

import argparse
import csv
import ipaddress
import json
import os
import struct
import subprocess
import time
from collections import Counter
from pathlib import Path

from observe_hero_traffic import now, sockets


CLIENT_IMAGES = {"stove": "EpicSeven.exe", "steam": "EpicSeven_Steam.exe"}


def publisher_hosts(cache):
    data = cache.read_bytes()
    page_size, = struct.unpack_from("<I", data, 24)
    if page_size != 4096:
        raise ValueError("Unexpected cache page size")
    metas = []
    for pos in (0, page_size):
        magic, version, size, _, root, _, _, pages, transaction, checksum = struct.unpack_from(
            "<4I6Q", data, pos + 16
        )
        digest = 14695981039346656037
        for byte in data[pos + 16:pos + 72]:
            digest = ((digest ^ byte) * 1099511628211) & 0xffffffffffffffff
        if (magic, version, size) == (0xed0cdaed, 2, page_size) and digest == checksum and pages * size <= len(data):
            metas.append((transaction, root, pages))
    if not metas:
        raise ValueError("Could not validate cache metadata")
    _, root, pages = max(metas)
    visited = set()

    def entries(pg):
        if pg >= pages or pg in visited:
            raise ValueError("Invalid cache page reference")
        visited.add(pg)
        pos = pg * page_size
        number, kind, count, overflow = struct.unpack_from("<QHHI", data, pos)
        end = (pg + overflow + 1) * page_size
        if number != pg or end > len(data) or pos + 16 + count * 16 > end:
            raise ValueError("Invalid cache page")
        for i in range(count):
            item = pos + 16 + 16 * i
            if kind == 1:
                child, = struct.unpack_from("<Q", data, item + 8)
                yield from entries(child)
            elif kind == 2:
                flag, offset, klen, vlen = struct.unpack_from("<4I", data, item)
                start = item + offset
                if start + klen + vlen > end:
                    raise ValueError("Cache entry exceeds page bounds")
                yield flag, data[start:start+klen], data[start+klen:start+klen+vlen]
            else:
                raise ValueError("Unexpected cache page type")

    buckets = {key: value for flag, key, value in entries(root) if flag == 1}
    bucket, = struct.unpack_from("<Q", buckets[b"fakeip"])
    mapping = {key: value for flag, key, value in entries(bucket) if flag == 0}
    return {
        str(ipaddress.IPv4Address(address)): name.decode("ascii")
        for name, address in mapping.items()
        if name.endswith((b".onstove.com", b".playstove.com", b".smilegate.com"))
        and len(address) == 4 and mapping.get(address) == name
    }


def game_pids(client="stove"):
    image = CLIENT_IMAGES[client]
    out = subprocess.check_output(["tasklist.exe", "/fi", f"IMAGENAME eq {image}", "/fo", "csv", "/nh"])
    return [int(row[1]) for row in csv.reader(out.decode("mbcs", errors="replace").splitlines())
            if len(row) >= 2 and row[0].casefold() == image.casefold()]


def observe(args):
    initial = publisher_hosts(args.cache)
    print(f"Ready: {len(initial)} verified publisher mappings", flush=True)
    deadline = time.monotonic() + args.wait_seconds
    started = False
    with args.output.open("x", encoding="utf-8") as out:
        while time.monotonic() < deadline:
            pids = game_pids(args.client)
            if pids and not started:
                started = True
                deadline = time.monotonic() + args.seconds
                print("Game observed. Sampling established TUN sockets.", flush=True)
            for pid in pids:
                try:
                    before = publisher_hosts(args.cache)
                    timestamp = now()
                    current = sockets(pid, args.local_ip)
                    after = publisher_hosts(args.cache)
                    hosts = Counter(before[ip] for _, ip, _ in current if ip in before and before[ip] == after.get(ip))
                    row = {"time": timestamp, "pid": pid, "hosts": hosts,
                           "unmatched": len(current) - sum(hosts.values())}
                except (OSError, ValueError, KeyError, struct.error, subprocess.SubprocessError) as exc:
                    row = {"time": now(), "pid": pid, "sample_error": type(exc).__name__}
                out.write(json.dumps(row) + "\n")
                out.flush()
            if started and not pids:
                print("Game exited.", flush=True)
                break
            time.sleep(0.7)
    if not started:
        raise SystemExit("No game process observed before the waiting period expired")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("local_ip")
    parser.add_argument("--client", choices=CLIENT_IMAGES, default="stove", help="Game distribution (default: stove)")
    parser.add_argument("--cache", type=Path, default=Path(os.environ["APPDATA"])/"maoxiong-vpn/mihomo/cache.db")
    parser.add_argument("--wait-seconds", type=int, default=300)
    parser.add_argument("--seconds", type=int, default=90)
    observe(parser.parse_args())
