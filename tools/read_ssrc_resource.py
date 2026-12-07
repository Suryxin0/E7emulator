"""Read one resource from SSRA v4 by exact path and dump info/head."""
import struct, sys
from pathlib import Path
sys.path.insert(0, r"F:/Codex/E7emulator/tools")
from compression import zstd

def main(directory, target):
    directory = Path(directory)
    manifest = (directory / "manifest.ssra").read_bytes()
    magic, version, build, num_chunks, num_files, _, names_at, names_size, chunks_at, files_at, _ = (
        struct.unpack_from("<4s5I5Q", manifest))
    strings = manifest[names_at:names_at + names_size]
    names = strings[:-1].split(b"\0")
    tb = target.encode()

    # chunk group map
    from collections import defaultdict
    groups = defaultdict(list)
    for i, raw_name in enumerate(names[:num_chunks]):
        part, group, _, data_size, file_size, _ = struct.unpack_from("<IHHQQQ", manifest, chunks_at + 32 * i)
        name = raw_name.decode("ascii")
        groups[group].append((directory / "chunks" / name, data_size))

    for i in range(num_files):
        _, _, position, packed, unpacked, _, name_at, method, group, _ = struct.unpack_from(
            "<IIQIIIIHHI", manifest, files_at + 40 * i)
        name = strings[name_at:strings.index(0, name_at)]
        if name != tb:
            continue
        for path, size in groups[group]:
            if position >= size:
                position -= size
                continue
            with path.open("rb") as h:
                h.seek(position)
                data = h.read(packed)
            if method == 1:
                data = zstd.decompress(data)
            print(f"name={name.decode()} packed={packed} unpacked={unpacked} method={method} decoded={len(data)}")
            out = Path(sys.argv[3]) if len(sys.argv) > 3 else None
            if out:
                out.write_bytes(data)
                print(f"written to {out}")
            else:
                print("first 64 bytes:", data[:64].hex())
                print("ascii head:", data[:200])
            return
    print("not found")

if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
