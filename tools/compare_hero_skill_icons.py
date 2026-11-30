"""Compare the three skill icons in the archived 2560 x 1376 hero screenshot."""

import argparse
import hashlib
import io
import json
import re
import subprocess
import sys
import zipfile
from pathlib import Path


def export_icons(directory):
    from inspect_startup_resources import read_resources

    _, icons = read_resources(directory, set(), pattern=re.compile(rb"skill/[^/]+\.png"))
    buffer = io.BytesIO()
    with zipfile.ZipFile(buffer, "w") as archive:
        for name, data in sorted(icons.items()):
            archive.writestr(name.decode(), data)
    sys.stdout.buffer.write(buffer.getvalue())


def compare(directory, screenshot, resource_python):
    import numpy as np
    from PIL import Image

    data = screenshot.read_bytes()
    screen = Image.open(io.BytesIO(data)).convert("RGB")
    if screen.size != (2560, 1376):
        raise ValueError("The crop coordinates apply to the recorded 2560 x 1376 layout")
    archive_bytes = subprocess.check_output([resource_python, __file__, "export", str(directory)])
    names = []
    references = []
    with zipfile.ZipFile(io.BytesIO(archive_bytes)) as archive:
        for name in archive.namelist():
            icon = Image.open(io.BytesIO(archive.read(name))).convert("RGBA")
            resized = icon.resize((32, 32), Image.Resampling.BILINEAR)
            references.append(np.asarray(resized)[7:25, 7:25, :3])
            names.append(name)
    references = np.stack(references).astype(np.float32)
    slots = []
    for x in (112, 175, 238):
        cx, cy = x * 2.56, 289 * 2.56
        best = np.full(len(references), np.inf)
        for side in (120, 128, 136, 144):
            for dx in (-5, 0, 5):
                for dy in (-5, 0, 5):
                    box = tuple(round(v) for v in (
                        cx + dx - side / 2, cy + dy - side / 2,
                        cx + dx + side / 2, cy + dy + side / 2,
                    ))
                    tile = screen.crop(box).resize((32, 32), Image.Resampling.BILINEAR)
                    center = np.asarray(tile)[7:25, 7:25]
                    error = np.abs(references - center).mean(axis=(1, 2, 3))
                    best = np.minimum(best, error)
        slots.append([
            {"path": names[i], "mean_absolute_error": round(float(best[i]), 2)}
            for i in np.argsort(best, kind="stable")[:2]
        ])
    return {"screenshot_sha256": hashlib.sha256(data).hexdigest(), "candidates": len(names), "slots": slots}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_subparsers(dest="mode", required=True)
    modes.add_parser("export").add_argument("gameres", type=Path)
    check = modes.add_parser("compare")
    check.add_argument("gameres", type=Path)
    check.add_argument("screenshot", type=Path)
    check.add_argument("--resource-python", default=sys.executable, help="Path to Python 3.14+ for SSRA and Zstandard")
    args = parser.parse_args()
    if args.mode == "export":
        export_icons(args.gameres)
    else:
        print(json.dumps(compare(args.gameres, args.screenshot, args.resource_python), indent=2))
