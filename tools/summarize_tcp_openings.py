"""Report first TCP data direction and format labels for complete observed openings."""

import argparse
import subprocess
from collections import Counter
from pathlib import Path


def observe(tshark, capture):
    lua = Path(__file__).with_name("tcp_opening_format.lua").resolve()
    command = [tshark, "-n", "-r", str(capture), "-X", f"lua_script:{lua}",
               "-o", "tcp.relative_sequence_numbers:TRUE",
               "-Y", "tcp.port == 3333 && (tcp.flags.syn == 1 || tcp.len > 0)", "-T", "fields"]
    for field in ("tcp.stream", "tcp.dstport", "tcp.flags.syn", "tcp.flags.ack",
                  "tcp.seq", "tcp.len", "e7opening.format"):
        command.extend(["-e", field])
    output = subprocess.run(command, capture_output=True, text=True, check=True).stdout
    streams = {}
    for line in output.splitlines():
        stream, dest, syn, ack, seq, size, label = line.split("\t")
        flow = streams.setdefault(stream, {})
        side = "client" if dest == "3333" else "server"
        if syn.lower() in ("true", "1"):
            if side == "client" and ack.lower() in ("false", "0"):
                flow["syn"] = True
            if side == "server" and ack.lower() in ("true", "1") and flow.get("syn"):
                flow["syn_ack"] = True
        if int(size):
            flow.setdefault("opening_seen", bool(flow.get("syn_ack")))
            flow.setdefault("first", side)
            flow.setdefault(side, (seq, label or "no label"))
    complete = [flow for flow in streams.values() if flow.get("opening_seen")
                and all(flow.get(side, (None,))[0] == "1" for side in ("client", "server"))]
    counts = Counter((flow["first"], flow["client"][1], flow["server"][1]) for flow in complete)
    return len(streams), counts


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tshark", default="tshark")
    parser.add_argument("captures", type=Path, nargs="+")
    args = parser.parse_args()
    combined = Counter()
    for capture in args.captures:
        streams, counts = observe(args.tshark, capture)
        print(f"{capture.name}: {counts.total()}/{streams} streams with both openings observed")
        combined.update(counts)
    for (first, client, server), count in combined.items():
        print(f"{count} streams: first={first}, client={client}, server={server}")
