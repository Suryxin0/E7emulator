"""Create and verify the project's one pinned STOVE build-23 snapshot."""

from __future__ import annotations

import hashlib
import json
import os
import shutil
import sys
from datetime import datetime, timezone
from pathlib import Path


SOURCE = Path(r"F:\Software\STOVE\Games\EpicSeven")
SNAPSHOT_ROOT = Path("local/client-snapshots/STOVE-PC-1.0.1031.0-local54-res23")
STAGING_ROOT = SNAPSHOT_ROOT.with_name(SNAPSHOT_ROOT.name + ".staging")
EXPECTED_EXE_SHA256 = "09ca7b4b14863eb98d6e3c0f1650f27d89cc2401ed73e6c744abe7d859cac275"
EXPECTED_RESOURCE_BUILD = 23
CHUNK_SIZE = 1024 * 1024

EXCLUDED_RULES = [
    "temp/inet/**",
    "chat_*.tbuser and chat_*.tmbx",
    "config.db, keep_config.db, combinedata_manifest/cacheii.db",
    "userdef.xmb",
    "gameres/patch-meta.json",
    "*.lock files",
    "*.c0 files",
]


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        while chunk := stream.read(CHUNK_SIZE):
            digest.update(chunk)
    return digest.hexdigest()


def excluded(relative: Path) -> bool:
    normalized = relative.as_posix().lower()
    name = relative.name.lower()
    return (
        normalized.startswith("temp/inet/")
        or (name.startswith("chat_") and relative.suffix.lower() in {".tbuser", ".tmbx"})
        or normalized in {
            "config.db",
            "keep_config.db",
            "combinedata_manifest/cacheii.db",
            "userdef.xmb",
            "gameres/patch-meta.json",
        }
        or name.endswith(".lock")
        or ".lock." in name
        or relative.suffix.lower() == ".c0"
    )


def main() -> int:
    snapshot_root = Path.cwd() / SNAPSHOT_ROOT
    staging_root = Path.cwd() / STAGING_ROOT
    game_root = SOURCE / "gameres"
    completion_path = game_root / "patch-complete.json"

    if not SOURCE.is_dir():
        raise FileNotFoundError(f"STOVE install not found: {SOURCE}")
    if snapshot_root.exists() or staging_root.exists():
        raise FileExistsError("Snapshot or staging directory already exists. Inspect it before continuing.")

    exe = SOURCE / "EpicSeven.exe"
    exe_hash = sha256(exe)
    if exe_hash != EXPECTED_EXE_SHA256:
        raise RuntimeError(f"Unexpected EpicSeven.exe SHA-256: {exe_hash}")

    completion = json.loads(completion_path.read_text(encoding="utf-8"))
    resource_build = completion.get("build_number")
    if resource_build != EXPECTED_RESOURCE_BUILD:
        raise RuntimeError(f"Unexpected resource build: {resource_build}")

    source_files = []
    for path in SOURCE.rglob("*"):
        if path.is_symlink():
            raise RuntimeError(f"Unexpected symbolic link in install: {path.relative_to(SOURCE)}")
        if not path.is_file():
            continue
        relative = path.relative_to(SOURCE)
        if not excluded(relative):
            source_files.append((relative, path.stat().st_size, path.stat().st_mtime_ns))
    source_files.sort(key=lambda item: item[0].as_posix().lower())

    if len(source_files) != 146:
        raise RuntimeError(f"Expected 146 retained files, found {len(source_files)}")

    staging_game = staging_root / "game"
    staging_game.mkdir(parents=True)
    records = []
    total_bytes = 0

    for relative, expected_size, initial_mtime in source_files:
        source_path = SOURCE / relative
        target_path = staging_game / relative
        target_path.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source_path, target_path)

        source_hash = sha256(source_path)
        copied_hash = sha256(target_path)
        source_stat = source_path.stat()
        if source_hash != copied_hash:
            raise IOError(f"Copy hash mismatch for {relative.as_posix()}")
        if source_stat.st_size != expected_size or source_stat.st_mtime_ns != initial_mtime:
            raise RuntimeError(f"Source changed during snapshot: {relative.as_posix()}")
        if target_path.stat().st_size != expected_size:
            raise IOError(f"Copy size mismatch for {relative.as_posix()}")

        total_bytes += expected_size
        records.append({
            "path": relative.as_posix(),
            "bytes": expected_size,
            "sha256": copied_hash,
        })

    manifest = {
        "created_at_utc": datetime.now(timezone.utc).isoformat(),
        "source": str(SOURCE),
        "client_file_version": "1.0.1031.0",
        "stove_install_version": 54,
        "resource_build": resource_build,
        "client_exe_sha256": exe_hash,
        "excluded_rules": EXCLUDED_RULES,
        "file_count": len(records),
        "total_bytes": total_bytes,
        "files": records,
    }
    manifest_path = staging_root / "manifest.json"
    manifest_path.write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

    os.replace(staging_root, snapshot_root)
    print(f"Snapshot created: {snapshot_root / 'game'}")
    print(f"Files: {len(records)}")
    print(f"Bytes: {total_bytes}")
    print(f"Manifest: {snapshot_root / 'manifest.json'}")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except Exception as error:
        print(f"Snapshot failed: {error}", file=sys.stderr)
        raise
