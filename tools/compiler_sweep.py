#!/usr/bin/env python3
import csv, shlex, subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / 'config/compiler_candidates.csv'
PROBES = [
    ROOT / 'src/compiler_probes/stream_probe.c',
    ROOT / 'src/compiler_probes/small_data_probe.c',
    ROOT / 'src/compiler_probes/math_probe.c',
    ROOT / 'src/compiler_probes/random_probe.c',
]
OUT = ROOT / 'build/compiler_sweep'

def resolve_exe(configured: Path):
    """Accept both the documented install layout and common release-tar layouts."""
    guesses = [
        configured,
        configured.parent / 'bin' / configured.name,
        configured.parent / 'xgcc',
        configured.parent / 'bin' / 'xgcc',
    ]
    for p in guesses:
        if p.exists() and p.is_file():
            return p
    return None

def main():
    OUT.mkdir(parents=True, exist_ok=True)
    tested = skipped = failed = 0
    with CONFIG.open(newline='') as f:
        for row in csv.DictReader(f):
            name = row['name']
            configured = ROOT / row['path']
            exe = resolve_exe(configured)
            if exe is None:
                print(f'SKIP {name}: missing {configured.relative_to(ROOT)} (and common xgcc/bin alternatives)')
                skipped += 1
                continue
            profile_out = OUT / name
            profile_out.mkdir(parents=True, exist_ok=True)
            for probe in PROBES:
                out = profile_out / f'{probe.stem}.s'
                cmd = [str(exe)] + shlex.split(row.get('flags','')) + ['-S', str(probe), '-o', str(out)]
                print('RUN ', ' '.join(shlex.quote(x) for x in cmd))
                try:
                    subprocess.run(cmd, cwd=ROOT, check=True)
                    tested += 1
                except (subprocess.CalledProcessError, OSError) as e:
                    print(f'FAIL {name}/{probe.name}: {e}')
                    failed += 1
    print(f'compiler sweep: probe_runs={tested}, skipped_profiles={skipped}, failed_runs={failed}; output={OUT.relative_to(ROOT)}')
    if tested == 0:
        print('No historical compiler binary is bundled; this is expected for a clean checkout.')

if __name__ == '__main__':
    main()
