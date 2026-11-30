"""Observe existing IPv4 TCP sockets belonging to one game process on its TUN adapter."""

import argparse
import csv
import json
import re
import subprocess
import threading
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime
from pathlib import Path


def now():
    return datetime.now().astimezone().isoformat(timespec="milliseconds")


def established_ipv4_tcp(*, timeout=None):
    output = subprocess.check_output(["netstat.exe", "-ano", "-p", "tcp"], timeout=timeout)
    rows = re.findall(rb"(?m)^\s*TCP\s+([\d.]+):(\d+)\s+([\d.]+):(\d+)\s+ESTABLISHED\s+(\d+)\s*$", output)
    return [(ip.decode(), int(lp), remote.decode(), int(rp), int(owner)) for ip, lp, remote, rp, owner in rows]


def sockets(pid, local_ip):
    return {(lp, remote, rp) for ip, lp, remote, rp, owner in established_ipv4_tcp()
            if owner == pid and ip == local_ip}


def sample_coverage(path, pid, local_ip, initial, stop):
    with path.open("x", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["time", "tracked_established", "untracked_established"])
        while not stop.is_set():
            current = sockets(pid, local_ip)
            writer.writerow([now(), len(initial & current), len(current - initial)])
            file.flush()
            stop.wait(1)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("tshark")
    parser.add_argument("device")
    parser.add_argument("local_ip")
    parser.add_argument("pid", type=int)
    parser.add_argument("--seconds", type=int, default=200)
    args = parser.parse_args()
    initial = sockets(args.pid, args.local_ip)
    if not initial:
        raise SystemExit("No matching established game connections")
    clauses = []
    for local_port, remote, remote_port in sorted(initial):
        forward = f"src host {args.local_ip} and src port {local_port} and dst host {remote} and dst port {remote_port}"
        reverse = f"src host {remote} and src port {remote_port} and dst host {args.local_ip} and dst port {local_port}"
        clauses.append(f"(({forward}) or ({reverse}))")
    args.output.mkdir(parents=True, exist_ok=False)
    meta = {"startRequested": now(), "initialSockets": len(initial), "durationSeconds": args.seconds}
    (args.output / "run.json").write_text(json.dumps(meta), encoding="utf-8")
    command = [args.tshark, "-i", args.device, "-p", "-n", "-l", "-s", "96",
               "-a", f"duration:{args.seconds}", "-f", "tcp and (" + " or ".join(clauses) + ")",
               "-T", "fields", "-e", "frame.time_epoch", "-e", "ip.src", "-e", "tcp.len"]
    stop = threading.Event()
    with ThreadPoolExecutor(max_workers=1) as executor:
        coverage = executor.submit(sample_coverage, args.output / "coverage.csv", args.pid, args.local_ip, initial, stop)
        try:
            with (args.output / "frames.csv").open("x", newline="") as file, (args.output / "status.txt").open("x") as status:
                writer = csv.writer(file)
                writer.writerow(["epoch", "direction", "tcp_bytes"])
                with subprocess.Popen(command, stdout=subprocess.PIPE, stderr=status, text=True) as proc:
                    for line in proc.stdout:
                        epoch, src, length = line.rstrip("\r\n").split("\t")
                        writer.writerow([epoch, "out" if src == args.local_ip else "in", int(length)])
                        file.flush()
                    if proc.wait():
                        raise RuntimeError("TShark failed; see status.txt")
        finally:
            stop.set()
            coverage.result()


if __name__ == "__main__":
    main()
