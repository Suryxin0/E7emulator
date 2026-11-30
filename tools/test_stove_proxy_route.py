"""One-launch Windows test for a process-scoped proxy route. Requires STOVE and the existing VPN."""

import argparse
import http.client
import json
import os
import socket
import subprocess
import sys
import tempfile
import threading
import time
from contextlib import closing
from pathlib import Path

from observe_game_hosts import game_pids, publisher_hosts
from observe_hero_traffic import established_ipv4_tcp


GAME = Path("F:/Software/Games/EpicSeven")
STOVE = Path("F:/Software/STOVE/STOVE.exe")
CORE = Path("F:/Software/maoxiong-vpn/data/flutter_assets/assets/mihomo/current/mihomo-windows-amd64-v1.exe")
VPN = Path(os.environ["APPDATA"]) / "maoxiong-vpn"
TARGET = "live-a-star-epic.game.playstove.com"


def control_request(port, target):
    conn = http.client.HTTPConnection("127.0.0.1", port, timeout=5)
    try:
        conn.set_tunnel(target, 443)
        conn.connect()
        conn.sock.sendall(b"route control\r\n")
        conn.sock.recv(1)
    except OSError:
        pass  # The observation socket deliberately closes the connection.
    finally:
        conn.close()


def stove_running():
    rows = subprocess.check_output(["tasklist.exe", "/fi", "IMAGENAME eq STOVE.exe", "/fo", "csv", "/nh"])
    return any(row.lower().startswith(b'"stove.exe",') for row in rows.splitlines())


def run(control, seconds, via_stove=False):
    target = "e7-route.test" if control else TARGET
    client = Path(sys.executable).name if control else "EpicSeven.exe"
    if not control and game_pids():
        raise RuntimeError("Close Epic Seven before starting the one-launch test")
    if via_stove and stove_running():
        raise RuntimeError("Exit STOVE normally first so the new launcher can inherit the temporary proxy")
    upstream = json.loads((VPN / "service_core_setting.json").read_text(encoding="utf-8-sig"))["mixed-port"]
    with socket.create_connection(("127.0.0.1", upstream), timeout=3):
        pass
    with closing(socket.socket()) as sink, tempfile.TemporaryDirectory() as temp:
        sink.bind(("127.0.0.1", 0))
        sink.listen()
        sink.settimeout(0.2)
        with closing(socket.socket()) as reservation:
            reservation.bind(("127.0.0.1", 0))
            port = reservation.getsockname()[1]
        config = Path(temp) / "route.yaml"
        config.write_text(f"""port: {port}
bind-address: 127.0.0.1
allow-lan: false
mode: rule
log-level: info
find-process-mode: always
tun:
  enable: false
proxies:
  - {{name: E7-PROBE, type: http, server: 127.0.0.1, port: {sink.getsockname()[1]}}}
  - {{name: CURRENT-VPN, type: http, server: 127.0.0.1, port: {upstream}}}
rules:
  - AND,((PROCESS-NAME,{client}),(DOMAIN,{target})),E7-PROBE
  - MATCH,CURRENT-VPN
""", encoding="utf-8")
        proxy = subprocess.Popen([str(CORE), "-d", temp, "-f", str(config)],
                                 stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        matched = threading.Event()

        def read_log():
            for line in proxy.stdout:
                if target.encode() in line and b"E7-PROBE" in line:
                    matched.set()

        logger = threading.Thread(target=read_log, daemon=True)
        logger.start()
        try:
            deadline = time.monotonic() + 5
            while True:
                if proxy.poll() is not None or time.monotonic() >= deadline:
                    raise RuntimeError("Temporary proxy did not start")
                try:
                    with socket.create_connection(("127.0.0.1", port), timeout=0.2):
                        break
                except OSError:
                    time.sleep(0.1)

            if control:
                threading.Thread(target=control_request, args=(port, target), daemon=True).start()
            else:
                env = os.environ.copy()
                env.update({key: f"http://127.0.0.1:{port}" for key in ("HTTP_PROXY", "HTTPS_PROXY", "ALL_PROXY")})
                if via_stove:
                    try:
                        subprocess.Popen([str(STOVE)], cwd=STOVE.parent, env=env)
                    except OSError as exc:
                        if exc.winerror != 740:  # Windows requires its normal elevation prompt.
                            raise
                        for key in ("HTTP_PROXY", "HTTPS_PROXY", "ALL_PROXY"):
                            os.environ[key] = env[key]
                        os.startfile(str(STOVE), cwd=str(STOVE.parent))
                    print("STOVE started. Click Play normally. Waiting up to 5 minutes.", flush=True)
                else:
                    subprocess.Popen([str(GAME / "ucldr_Epic7_GL_loader_x64.exe"), "EpicSeven.exe"], cwd=GAME, env=env)
                    print("Original loader started. Waiting for game and route evidence.", flush=True)
            accepted = False
            seen = set()
            direct_target = False
            ingress = False
            deadline = time.monotonic() + (300 if via_stove else seconds)
            while time.monotonic() < deadline:
                try:
                    peer, _ = sink.accept()
                except TimeoutError:
                    pass
                else:
                    peer.close()  # Transport evidence only. Do not read application data.
                    accepted = True
                if accepted and matched.wait(0.3):
                    break
                if not control:
                    pids = game_pids()
                    if pids and not seen and via_stove:
                        deadline = time.monotonic() + seconds
                    seen.update(pids)
                    if pids:
                        mapping = publisher_hosts(VPN / "mihomo/cache.db")
                        for _, _, addr, dest, pid in established_ipv4_tcp(timeout=3):
                            if pid in pids:
                                ingress |= addr == "127.0.0.1" and dest == port
                                direct_target |= mapping.get(addr) == target
                    elif seen:
                        break
            print(json.dumps({"client": client, "target": target, "game_pids": sorted(seen),
                              "proxy_ingress_sampled": ingress, "tun_target_sampled": direct_target,
                              "target_rule_logged": matched.is_set(), "local_accept": accepted}), flush=True)
            return accepted and matched.is_set()
        finally:
            proxy.terminate()
            proxy.wait(timeout=5)
            logger.join(timeout=2)
            proxy.stdout.close()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--control", action="store_true", help="Use Python and a test name without launching the game")
    mode.add_argument("--via-stove", action="store_true", help="Start STOVE for a normal Play launch")
    mode.add_argument("--direct-loader", action="store_true", help="Reproduce the separate loader/IPC experiment")
    parser.add_argument("--seconds", type=int, default=55)
    args = parser.parse_args()
    raise SystemExit(0 if run(args.control, args.seconds, args.via_stove) else 1)
