"""Measure TCP data lengths on the TUN and retain frames attributable to a sampled game socket."""

import argparse
import bisect
import csv
import json
import os
import subprocess
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from observe_game_hosts import publisher_hosts
from observe_hero_traffic import sockets


def sample(pid, local_ip, cache, stop, snapshots):
    while True:
        before = time.time()
        current = sockets(pid, local_ip)
        after = time.time()
        snapshots.append(((before + after) / 2, current, publisher_hosts(cache)))
        if stop.wait(0.35):
            # Supply a last socket snapshot for packets at the end of the capture.
            snapshots.append((time.time(), sockets(pid, local_ip), publisher_hosts(cache)))
            break


def attribute(frame, snapshots, times, local_ip):
    epoch, src, sport, dst, dport, length = frame
    instant = float(epoch)
    index = bisect.bisect_left(times, instant)
    adjacent = snapshots[max(0, index - 1):index + 1]
    if src == local_ip:
        key, direction = (int(sport), dst, int(dport)), "out"
    else:
        key, direction = (int(dport), src, int(sport)), "in"
    nearby = [s for s in adjacent if abs(s[0] - instant) <= 1.5]
    owners = [s for s in nearby if key in s[1]]
    if not owners:
        return None
    labels = {s[2].get(key[1], "unmapped") for s in nearby}
    host = labels.pop() if len(labels) == 1 else "mapping_changed"
    quality = "bracketed" if len(owners) == 2 else "one_sided"
    return epoch, host, direction, int(length), quality


def observe(args):
    mapping = publisher_hosts(args.cache)
    initial = sockets(args.pid, args.local_ip)
    if not initial:
        raise ValueError("Game has no established TUN sockets")
    addresses = set(mapping) | {ip for _, ip, _ in initial}
    remote_filter = " or ".join(f"host {ip}" for ip in sorted(addresses))
    capture_filter = f"ip and tcp and host {args.local_ip} and ({remote_filter})"
    args.output.mkdir(parents=True, exist_ok=False)
    command = [args.tshark, "-i", args.device, "-p", "-n", "-l", "-s", "96", "-a", f"duration:{args.seconds}",
               "-f", capture_filter, "-Y", "tcp.len > 0", "-T", "fields"]
    for field in ("frame.time_epoch", "ip.src", "tcp.srcport", "ip.dst", "tcp.dstport", "tcp.len"):
        command.extend(["-e", field])
    snapshots = []
    frames = []
    stop = threading.Event()
    with (args.output / "status.txt").open("x") as status, ThreadPoolExecutor(max_workers=1) as pool:
        sampling = pool.submit(sample, args.pid, args.local_ip, args.cache, stop, snapshots)
        try:
            with subprocess.Popen(command, stdout=subprocess.PIPE, stderr=status, text=True) as proc:
                for line in proc.stdout:
                    frames.append(line.rstrip().split("\t"))
                    if len(frames) == 1:
                        print("First TCP data frame observed.", flush=True)
                if proc.wait():
                    raise RuntimeError("TShark capture failed; see status.txt")
        finally:
            stop.set()
            sampling.result()

    times = [s[0] for s in snapshots]
    retained = 0
    with (args.output / "frames.csv").open("x", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["epoch", "host", "direction", "tcp_bytes", "ownership"])
        for frame in frames:
            row = attribute(frame, snapshots, times, args.local_ip)
            if row:
                writer.writerow(row)
                retained += 1
    with (args.output / "coverage.csv").open("x", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["epoch", "established", "outside_remote_filter"])
        for epoch, current, _ in snapshots:
            writer.writerow([epoch, len(current), sum(ip not in addresses for _, ip, _ in current)])
    meta = {"pid": args.pid, "seconds": args.seconds, "data_frames_in_filter": len(frames),
            "retained": retained, "snapshots": len(snapshots)}
    (args.output / "run.json").write_text(json.dumps(meta, indent=2), encoding="utf-8")
    print(json.dumps(meta))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("tshark")
    parser.add_argument("device")
    parser.add_argument("local_ip")
    parser.add_argument("pid", type=int)
    parser.add_argument("--seconds", type=int, default=160)
    parser.add_argument("--cache", type=Path, default=Path(os.environ["APPDATA"])/"maoxiong-vpn/mihomo/cache.db")
    observe(parser.parse_args())
