#!/usr/bin/env python3
"""pack.py FILE.zip : check all pictures of masters/ and pack them (the same pictures always give the same file)

Checked: names, that each PNG is whole (every checksum in it), its size (10 x 12 pixels for one of the original), RGBA,
and that a mask has the size of its picture."""
import re
import struct
import sys
import zipfile
import zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
NAME = re.compile(r"masters/(GEODATA|GEOGRAPH|TERRAIN|UFOGRAPH|UNITS)/[A-Z0-9_]+\.[A-Z]{3}/(look[1-3]/)?\d{3}\.(png|mask)")


def picture(path):
    """(width, height, colour type) of a whole PNG"""
    b = path.read_bytes()
    if b[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("not a PNG")
    at, head, data = 8, None, zlib.decompressobj()
    raw = 0
    while True:
        n, kind = struct.unpack(">I4s", b[at:at + 8])
        body = b[at + 8:at + 8 + n]
        if zlib.crc32(kind + body) != struct.unpack(">I", b[at + 8 + n:at + 12 + n])[0]:
            raise ValueError("damaged")
        if kind == b"IHDR":
            head = struct.unpack(">IIBB", body[:10])
        elif kind == b"IDAT":
            raw += len(data.decompress(body))
        elif kind == b"IEND":
            break
        at += 12 + n
    w, h, depth, colour = head
    if depth != 8 or raw != h * (1 + w * {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[colour]):
        raise ValueError("not 8 bits for a channel, or cut short")
    return w, h, colour


def check(path):
    name = path.relative_to(HERE).as_posix()
    try:
        if not NAME.fullmatch(name):
            raise ValueError("name")
        w, h, colour = picture(path)
        if w % 10 or h % 12:
            raise ValueError(f"size {w}x{h}")
        if path.suffix == ".png" and colour != 6:
            raise ValueError("not RGBA")
        if path.suffix == ".mask" and picture(path.with_suffix(".png"))[:2] != (w, h):
            raise ValueError("another size than its picture")
    except (ValueError, OSError, struct.error, zlib.error, KeyError, TypeError) as e:
        return f"{name}: {e}"


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    files = sorted(p for p in (HERE / "masters").rglob("*") if p.is_file())
    with ThreadPoolExecutor(4) as pool:
        bad = [m for m in pool.map(check, files) if m]
    if bad or not files:
        sys.exit("\n".join([*bad[:50], f"{len(bad)} of {len(files)} files are wrong"]))
    with zipfile.ZipFile(sys.argv[1], "w", zipfile.ZIP_STORED) as z:        # PNG is compressed already
        for p in files:
            i = zipfile.ZipInfo(p.relative_to(HERE).as_posix(), (1980, 1, 1, 0, 0, 0))
            i.external_attr = 0o644 << 16
            z.writestr(i, p.read_bytes())
    print(f"{len(files)} files, {Path(sys.argv[1]).stat().st_size / 1e6:.0f} MB")


if __name__ == "__main__":
    main()
