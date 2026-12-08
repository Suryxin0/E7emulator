"""
Scan EXE .rdata section for gateway/key_id/config URL strings.
Usage: python -I tools/scan_rdata_urls.py
"""
import re
import sys

EXE_PATH = r"F:\Software\STOVE\Games\EpicSeven\EpicSeven.exe"
# .rdata section: raw offset 0x1A12400, size 0x689800
RDATA_FOFF = 0x1A12400
RDATA_SIZE = 0x689800

# Patterns to search for
PATTERNS = [
    rb'(?:gateway|key_id|GatewayConf|/conf|server_public_key|server_key|pubkey|public_key)[^\x00]{0,200}',
    rb'https?://[a-zA-Z0-9._\-/:%?&=+]{10,200}',
    rb'(?:ak-live|playstove|onstove|epicgames)[^\x00]{0,100}',
]

with open(EXE_PATH, "rb") as f:
    f.seek(RDATA_FOFF)
    blob = f.read(RDATA_SIZE)

hits = {}
for pat in PATTERNS:
    for m in re.finditer(pat, blob, re.IGNORECASE):
        foff = RDATA_FOFF + m.start()
        key = m.group()
        if key not in hits:
            hits[key] = foff

# Sort by file offset and print
for raw, foff in sorted(hits.items(), key=lambda x: x[1]):
    try:
        line = raw.decode("ascii", errors="replace").replace("\r", "\\r").replace("\n", "\\n")
    except Exception:
        line = repr(raw)
    sys.stdout.buffer.write(f"@0x{foff:x}: {line[:180]}\n".encode("utf-8", errors="replace"))

print(f"\n[done] {len(hits)} unique hits in .rdata")
