"""List SSRA v4 index paths matching config/key/gate-like keywords."""
import re, struct, sys
from pathlib import Path

def main(directory):
    manifest = (Path(directory) / "manifest.ssra").read_bytes()
    magic, version, build, num_chunks, num_files, _, names_at, names_size, chunks_at, files_at, _ = (
        struct.unpack_from("<4s5I5Q", manifest))
    strings = manifest[names_at:names_at + names_size]
    names = strings[:-1].split(b"\0")
    file_names = [n.decode("ascii") for n in names[num_chunks:]]
    kw = re.compile(r"(key|gate|crypt|server|config|version|network|conn|handshake|lobby|login|auth)", re.I)
    hits = [n for n in file_names if kw.search(n)]
    for n in hits:
        print(n)
    print(f"--- total indexed={num_files} hits={len(hits)}")

if __name__ == "__main__":
    main(sys.argv[1])
