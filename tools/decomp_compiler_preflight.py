#!/usr/bin/env python3
"""Authenticate the recovered Sony cc1 and test execution, not byte matching."""
import argparse
import hashlib
import json
import subprocess
import tempfile
from pathlib import Path

CC1_SHA = '0359379289db8e3904b8ed3b25b422ca631c8d71ab2f543d533c39ed2967764f'


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--cc1', required=True, type=Path)
    p.add_argument('--runner', nargs='*', default=[], help='e.g. qemu-i386; omit for native execution')
    p.add_argument('--out', required=True, type=Path)
    a = p.parse_args()
    digest = hashlib.sha256(a.cc1.read_bytes()).hexdigest()
    result = {'compiler_sha256': digest, 'authenticated': digest == CC1_SHA,
              'runner': a.runner, 'scope': 'Compiler execution smoke test only, not matching C',
              'passed': False}
    if result['authenticated']:
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            source, asm = tmp/'probe.i', tmp/'probe.s'
            source.write_text('int hybrid_probe(int x) { return x + 3; }\n')
            try:
                # Simple preprocessed input; no historical per-function flags asserted here.
                proc = subprocess.run([*a.runner, str(a.cc1.resolve()), '-quiet', '-O2',
                                       str(source), '-o', str(asm)], capture_output=True,
                                      text=True, timeout=30)
                result.update(returncode=proc.returncode, stdout=proc.stdout,
                              stderr=proc.stderr)
                if asm.is_file():
                    result['passed'] = proc.returncode == 0 and 'hybrid_probe' in asm.read_text()
                    result['assembly_sha256'] = hashlib.sha256(asm.read_bytes()).hexdigest()
            except (OSError, subprocess.TimeoutExpired) as exc:
                result['error'] = str(exc)
    else:
        result['error'] = 'Wrong compiler executable'
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text(json.dumps(result, indent=2)+'\n')
    print(json.dumps(result, indent=2))
    return 0 if result['passed'] else 1

if __name__ == '__main__':
    raise SystemExit(main())
