#!/usr/bin/env python3
import argparse, hashlib, struct
from pathlib import Path

HEADER_SIZE = 0x800
EXPECTED = {
    "magic": b"PS-X EXE",
    "load": 0x80010000,
    "size": 0xCA800,
    "entry": 0x8006C8C0,
    "sha256": "968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401",
}

def parse(data: bytes):
    if data[:8] != EXPECTED["magic"]:
        raise SystemExit("not a PS-X EXE")
    return {
        "entry": struct.unpack_from("<I", data, 0x10)[0],
        "load": struct.unpack_from("<I", data, 0x18)[0],
        "size": struct.unpack_from("<I", data, 0x1C)[0],
        "stack": struct.unpack_from("<I", data, 0x30)[0],
    }

def extract(src: Path, out: Path):
    data = src.read_bytes()
    info = parse(data)
    sha = hashlib.sha256(data).hexdigest()
    for k in ("entry", "load", "size"):
        if info[k] != EXPECTED[k]:
            raise SystemExit(f"wrong JP build: {k}={info[k]:#x}, expected {EXPECTED[k]:#x}")
    if sha != EXPECTED["sha256"]:
        raise SystemExit(f"wrong JP build SHA-256: {sha}")
    payload = data[HEADER_SIZE:HEADER_SIZE + info["size"]]
    if len(payload) != info["size"]:
        raise SystemExit("truncated payload")
    out.mkdir(parents=True, exist_ok=True)
    (out / "header.bin").write_bytes(data[:HEADER_SIZE])
    (out / "payload.bin").write_bytes(payload)
    print(f"JP 5.877 OK: entry={info['entry']:#010x} load={info['load']:#010x} size={info['size']:#x}")

def pack(header: Path, image: Path, out: Path):
    h = header.read_bytes(); b = image.read_bytes()
    if len(h) != HEADER_SIZE: raise SystemExit("header must be 0x800 bytes")
    if len(b) != EXPECTED["size"]: raise SystemExit(f"image must be {EXPECTED['size']:#x} bytes, got {len(b):#x}")
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(h+b)

def main():
    ap=argparse.ArgumentParser(); sub=ap.add_subparsers(dest="cmd",required=True)
    a=sub.add_parser("extract"); a.add_argument("src",type=Path); a.add_argument("out",type=Path)
    a=sub.add_parser("pack"); a.add_argument("header",type=Path); a.add_argument("image",type=Path); a.add_argument("out",type=Path)
    ns=ap.parse_args()
    extract(ns.src,ns.out) if ns.cmd=="extract" else pack(ns.header,ns.image,ns.out)
if __name__=="__main__": main()
