#!/usr/bin/env python3
import argparse, hashlib
from pathlib import Path
ap=argparse.ArgumentParser(); ap.add_argument("file",type=Path); ap.add_argument("expected"); ns=ap.parse_args()
h=hashlib.sha256(ns.file.read_bytes()).hexdigest(); print(f"SHA-256 {h}")
if h.lower()!=ns.expected.lower(): raise SystemExit("MISMATCH")
print("MATCH")
