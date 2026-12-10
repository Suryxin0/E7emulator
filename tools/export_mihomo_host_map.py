"""Export verified Mihomo fake-IP mappings for selected STOVE hosts."""

from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

from observe_game_hosts import publisher_hosts


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("cache", type=Path)
    parser.add_argument("hosts", nargs="+", help="Publisher host names to export")
    args = parser.parse_args()
    try:
        mapping = publisher_hosts(args.cache)
    except KeyError as exc:
        print(
            f"Mihomo cache has no {exc.args[0]!r} bucket. Enable TUN/Fake-IP mode and retry.",
            file=sys.stderr,
        )
        return 2
    except (OSError, ValueError, struct.error) as exc:
        print(f"Could not read a valid Mihomo cache: {exc}", file=sys.stderr)
        return 2
    missing = [host for host in args.hosts if not any(name == host for name in mapping.values())]
    if missing:
        print("Missing verified fake-IP mapping: " + ", ".join(missing), file=sys.stderr)
        return 2
    result = {
        address: host
        for address, host in mapping.items()
        if host in args.hosts
    }
    print(json.dumps(result, ensure_ascii=False, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
