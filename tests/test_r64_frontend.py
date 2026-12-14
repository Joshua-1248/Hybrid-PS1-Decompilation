#!/usr/bin/env python3
"""Real X11/SDL test of global quickload; private JP assets required.
Run via xvfb-run -a python3 tests/test_r64_frontend.py EXE [--old-exe EXE].
No production test hooks. The test uses actual SDL keyboard taps and an R63 save.
"""
import argparse, os, subprocess, tempfile, time
from pathlib import Path
from test_r59_frontend import x, display, root, find, tap, key, wait_for

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('exe',type=Path);p.add_argument('--old-exe',type=Path)
    p.add_argument('--mode',choices=['classic','modern'],default='classic')
    p.add_argument('--negative',action='store_true')
    p.add_argument('--snapshot',type=Path,help='Use an existing initialized retail checkpoint instead of seeding')
    a=p.parse_args()
    with tempfile.TemporaryDirectory(prefix='hybrid-r64-') as d:
        base=Path(d);cfg=base/'controls.cfg';save=Path(str(cfg)+'.quicksave')
        cfg.write_text(f'options {65536 if a.mode=="modern" else 0}\nrenderer 0\n')
        env={**os.environ,'HYBRID_CONTROLS_CONFIG':str(cfg),'SDL_AUDIODRIVER':'dummy','HYBRID_MAX_FRAMES':'3600'}
        def run(binary,scenario,logname):
            log=base/logname
            with log.open('w') as out:
                proc=subprocess.Popen([str(binary.resolve())],cwd=binary.resolve().parent,stdout=out,stderr=subprocess.STDOUT,env=env)
                try:
                    win=wait_for(lambda:find(root));assert win,'missing SDL window'
                    x.XSetInputFocus(display,win,1,0);x.XSync(display,0)
                    scenario(lambda:log.read_text())
                finally:
                    key('Up',0);tap('Escape')
                    try:proc.wait(4)
                    except subprocess.TimeoutExpired:proc.terminate();proc.wait()
                    print(log.read_text()[-2200:])
        def seed(log):
            time.sleep(1.2);tap('F5');assert wait_for(save.exists,12),log()
        if a.snapshot: save.write_bytes(a.snapshot.read_bytes())
        else: run(a.old_exe or a.exe,seed,'seed.log')
        original=save.read_bytes()
        def scenario(log):
            # Load immediately in a fresh process, before entering gameplay.
            tap('F9');assert wait_for(lambda:log().count('Quickload restored')==1,10),log()
            # Open the host overlay, with movement held; load without closing it.
            key('Up',1);tap('F12');time.sleep(.35);tap('F9')
            if a.negative:
                time.sleep(.8);assert log().count('Quickload restored')==1,log();return
            assert wait_for(lambda:log().count('Quickload restored')==2,10),log()
            key('Up',0)
            # The successful load closed the overlay; holding load cannot repeat.
            key('F9',1);assert wait_for(lambda:log().count('Quickload restored')==3,10),log()
            time.sleep(.4);assert log().count('Quickload restored')==3,log();key('F9',0)
            # Loading does not modify the existing save file.
            assert save.read_bytes()==original
        run(a.exe,scenario,'restore.log')
    print('R64 SDL '+('negative R63 overlay control' if a.negative else 'startup, open overlay, repeated load, held input and unchanged snapshot')+' PASS')
if __name__=='__main__':main()
