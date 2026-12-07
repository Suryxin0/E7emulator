"""Find exact paths in SSRA manifest, and read content of small ones."""
import struct, sys
from pathlib import Path

def main(directory, pattern):
    manifest = (Path(directory) / "manifest.ssra").read_bytes()
    magic, version, build, num_chunks, num_files, _, names_at, names_size, chunks_at, files_at, _ = (
        struct.unpack_from("<4s5I5Q", manifest))
    strings = manifest[names_at:names_at + names_size]
    names = strings[:-1].split(b"\0")
    q = pattern.encode()
    hits = [n.decode("ascii") for n in names[num_chunks:] if q in n]
    for h in hits:
        print(h)
    print(f"--- {len(hits)} hits ---")

if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
