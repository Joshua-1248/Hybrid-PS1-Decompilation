#!/usr/bin/env python3
"""Create synthetic Red Book test tracks in an EMPTY scratch music directory.
Never point this at your real soundtrack. Files are test signals, not music.
"""
import argparse
import pathlib
import struct
import wave

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('output', type=pathlib.Path)
a = parser.parse_args()
a.output.mkdir(parents=True, exist_ok=True)
if any(a.output.iterdir()):
    parser.error('output directory must be empty')
for track, seconds in enumerate((164, 207, 201, 191, 207), 2):
    frame = struct.pack('<hh', 1000 * track, -1000 * track)
    with wave.open(str(a.output / f'{track:02d}-Track{track:02d}.wav'), 'wb') as f:
        f.setparams((2, 2, 44100, 0, 'NONE', 'not compressed'))
        block = frame * 44100
        for _ in range(seconds):
            f.writeframesraw(block)
