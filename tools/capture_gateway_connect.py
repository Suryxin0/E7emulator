"""Capture a raw TCP stream received through an HTTP CONNECT proxy.

The tool is intended for one STOVE gateway observation.  It accepts CONNECT
from the local routing proxy, opens the requested upstream TCP connection,
then copies bytes in both directions while writing a JSONL event log and two
raw half-stream files.
"""

from __future__ import annotations

import argparse
import base64
import json
import socket
import threading
import time
from pathlib import Path


def read_connect(client: socket.socket) -> tuple[str, int, bytes]:
    client.settimeout(10)
    data = bytearray()
    while b"\r\n\r\n" not in data:
        chunk = client.recv(4096)
        if not chunk:
            raise ConnectionError("proxy closed before CONNECT headers")
        data.extend(chunk)
        if len(data) > 16 * 1024:
            raise ValueError("CONNECT headers exceed 16 KiB")
    header, remainder = bytes(data).split(b"\r\n\r\n", 1)
    line = header.split(b"\r\n", 1)[0].decode("ascii", "strict")
    method, authority, version = line.split(" ", 2)
    if method.upper() != "CONNECT" or not version.startswith("HTTP/"):
        raise ValueError(f"unsupported proxy request: {line}")
    host, separator, port_text = authority.rpartition(":")
    if not separator or not host or not port_text.isdigit():
        raise ValueError(f"invalid CONNECT authority: {authority}")
    port = int(port_text)
    if not 1 <= port <= 65535:
        raise ValueError(f"invalid CONNECT port: {port}")
    return host.strip("[]"), port, remainder


def emit(log, lock: threading.Lock, event: dict) -> None:
    with lock:
        log.write(json.dumps(event, ensure_ascii=False) + "\n")
        log.flush()


def recv_exact(source: socket.socket, size: int) -> bytes:
    data = bytearray()
    while len(data) < size:
        chunk = source.recv(size - len(data))
        if not chunk:
            raise ConnectionError("socket closed before the expected response length")
        data.extend(chunk)
    return bytes(data)


def pump(
    source: socket.socket,
    destination: socket.socket,
    direction: str,
    raw: object,
    log,
    lock: threading.Lock,
    started: float,
) -> None:
    try:
        while True:
            chunk = source.recv(64 * 1024)
            if not chunk:
                break
            destination.sendall(chunk)
            raw.write(chunk)
            raw.flush()
            emit(log, lock, {
                "event": "data",
                "direction": direction,
                "time_ms": round((time.monotonic() - started) * 1000, 3),
                "length": len(chunk),
                "data_b64": base64.b64encode(chunk).decode("ascii"),
            })
    except OSError as exc:
        emit(log, lock, {
            "event": "pump_error",
            "direction": direction,
            "error": str(exc),
        })
    finally:
        try:
            destination.shutdown(socket.SHUT_WR)
        except OSError:
            pass


def write_initial_client_data(
    upstream: socket.socket,
    initial: bytes,
    raw,
    log,
    lock: threading.Lock,
    started: float,
) -> None:
    if not initial:
        return
    upstream.sendall(initial)
    raw.write(initial)
    raw.flush()
    emit(log, lock, {
        "event": "data",
        "direction": "c2s",
        "time_ms": round((time.monotonic() - started) * 1000, 3),
        "length": len(initial),
        "data_b64": base64.b64encode(initial).decode("ascii"),
        "source": "connect_read_buffer",
    })


def connect_via_socks5(proxy: tuple[str, int], host: str, port: int) -> socket.socket:
    """Connect to *host* through a no-auth SOCKS5 proxy with remote DNS."""
    sock = socket.create_connection(proxy, timeout=10)
    try:
        sock.sendall(b"\x05\x01\x00")
        if recv_exact(sock, 2) != b"\x05\x00":
            raise ConnectionError("SOCKS5 proxy does not accept no-auth mode")
        encoded = host.encode("idna")
        if len(encoded) > 255:
            raise ValueError("upstream host name is too long for SOCKS5")
        request = b"\x05\x01\x00\x03" + bytes([len(encoded)]) + encoded
        request += port.to_bytes(2, "big")
        sock.sendall(request)
        response = recv_exact(sock, 4)
        if len(response) != 4 or response[:2] != b"\x05\x00":
            raise ConnectionError(f"SOCKS5 CONNECT failed: {response.hex()}")
        address_type = response[3]
        address_size = {1: 4, 4: 16}.get(address_type)
        if address_type == 3:
            length = recv_exact(sock, 1)
            address_size = length[0]
        if address_size is None:
            raise ConnectionError(f"SOCKS5 returned unsupported address type {address_type}")
        remaining = address_size + 2
        while remaining:
            chunk = sock.recv(remaining)
            if not chunk:
                raise ConnectionError("SOCKS5 response ended before bind address")
            remaining -= len(chunk)
        sock.settimeout(None)
        return sock
    except Exception:
        sock.close()
        raise


def capture(
    client: socket.socket,
    output: Path,
    mapping: dict[str, str],
    upstream_socks: tuple[str, int] | None,
) -> None:
    log_path = output.with_suffix(".jsonl")
    c2s_path = output.with_suffix(".c2s.bin")
    s2c_path = output.with_suffix(".s2c.bin")
    output.parent.mkdir(parents=True, exist_ok=True)
    lock = threading.Lock()
    with client, log_path.open("w", encoding="utf-8") as log:
        try:
            requested_host, port, initial = read_connect(client)
            upstream_host = mapping.get(requested_host, requested_host)
            if upstream_socks:
                upstream = connect_via_socks5(upstream_socks, upstream_host, port)
            else:
                upstream = socket.create_connection((upstream_host, port), timeout=10)
                upstream.settimeout(None)
        except Exception as exc:
            emit(log, lock, {"event": "connect_error", "error": str(exc)})
            client.sendall(b"HTTP/1.1 502 Bad Gateway\r\nConnection: close\r\n\r\n")
            return

        with upstream, c2s_path.open("wb") as c2s, s2c_path.open("wb") as s2c:
            client.sendall(b"HTTP/1.1 200 Connection Established\r\n\r\n")
            started = time.monotonic()
            emit(log, lock, {
                "event": "connected",
                "requested_host": requested_host,
                "upstream_host": upstream_host,
                "port": port,
                "initial_client_bytes": len(initial),
            })
            write_initial_client_data(upstream, initial, c2s, log, lock, started)
            left = threading.Thread(
                target=pump,
                args=(client, upstream, "c2s", c2s, log, lock, started),
                daemon=True,
            )
            right = threading.Thread(
                target=pump,
                args=(upstream, client, "s2c", s2c, log, lock, started),
                daemon=True,
            )
            left.start()
            right.start()
            left.join()
            right.join()
            emit(log, lock, {"event": "closed"})


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--listen", type=int, default=33330)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument(
        "--map-json",
        type=Path,
        help="JSON object mapping intercepted fake IPs to their real host names.",
    )
    parser.add_argument(
        "--upstream-socks",
        help="SOCKS5 proxy for the upstream connection, in HOST:PORT form.",
    )
    parser.add_argument(
        "--max-connections",
        type=int,
        default=0,
        help="Stop after this many CONNECTs. Zero keeps accepting connections.",
    )
    args = parser.parse_args()
    if args.max_connections < 0:
        parser.error("--max-connections must be zero or greater")
    upstream_socks = None
    if args.upstream_socks:
        proxy_host, separator, proxy_port = args.upstream_socks.rpartition(":")
        if not separator or not proxy_host or not proxy_port.isdigit():
            parser.error("--upstream-socks must use HOST:PORT")
        upstream_socks = (proxy_host, int(proxy_port))
    mapping = {}
    if args.map_json:
        # Windows PowerShell 5.1 writes UTF-8 JSON with a BOM by default.
        mapping = json.loads(args.map_json.read_text(encoding="utf-8-sig"))
        if not isinstance(mapping, dict) or any(
            not isinstance(key, str) or not isinstance(value, str)
            for key, value in mapping.items()
        ):
            parser.error("--map-json must contain a JSON object of string values")
    active = []

    def output_for_connection(index: int) -> Path:
        if index == 1:
            candidate = args.output
        else:
            candidate = args.output.with_name(
                f"{args.output.stem}-{index:02d}{args.output.suffix}"
            )
        while any(candidate.with_suffix(suffix).exists() for suffix in (".jsonl", ".c2s.bin", ".s2c.bin")):
            index += 1
            candidate = args.output.with_name(
                f"{args.output.stem}-{index:02d}{args.output.suffix}"
            )
        return candidate

    with socket.socket() as listener:
        listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        listener.bind(("127.0.0.1", args.listen))
        listener.listen(8)
        print(f"CONNECT proxy listening on 127.0.0.1:{args.listen}", flush=True)
        accepted = 0
        while args.max_connections == 0 or accepted < args.max_connections:
            client, address = listener.accept()
            accepted += 1
            output = output_for_connection(accepted)
            print(f"accepted {address}; saving {output}", flush=True)
            worker = threading.Thread(
                target=capture,
                args=(client, output, mapping, upstream_socks),
                daemon=True,
            )
            worker.start()
            active.append(worker)
        for worker in active:
            worker.join()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
