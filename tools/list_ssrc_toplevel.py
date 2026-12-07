"""Count all SSRA v4 indexed paths by top-level directory and extension."""
import struct, sys, collections
from pathlib import Path

def main(directory):
    manifest = (Path(directory) / "manifest.ssra").read_bytes()
    magic, version, build, num_chunks, num_files, _, names_at, names_size, chunks_at, files_at, _ = (
        struct.unpack_from("<4s5I5Q", manifest))
    strings = manifest[names_at:names_at + names_size]
    names = strings[:-1].split(b"\0")
    file_names = [n.decode("ascii") for n in names[num_chunks:]]
    top = collections.Counter(n.split("/")[0] for n in file_names)
    ext = collections.Counter(n.rsplit(".", 1)[-1] if "." in n else "(none)" for n in file_names)
    print("== top-level dirs ==")
    for k, v in top.most_common(40):
        print(f"{v:7d}  {k}")
    print("== extensions ==")
    for k, v in ext.most_common(40):
        print(f"{v:7d}  {k}")

if __name__ == "__main__":
    main(sys.argv[1])
