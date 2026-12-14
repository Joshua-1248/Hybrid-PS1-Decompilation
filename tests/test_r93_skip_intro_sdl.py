#!/usr/bin/env python3
"""Real X11/SDL menu persistence and intro selection with private JP disc."""
import argparse, os, subprocess, tempfile, time
from pathlib import Path
import numpy as np
from test_r66_intro_tims import capture, tim_rgb, x, display, root, find, tap, wait_for

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('exe',type=Path);p.add_argument('disc',type=Path);a=p.parse_args()
    exe=a.exe.resolve(); warning=tim_rgb(a.disc/'STARTUP/WARNING.TIM'); logo=tim_rgb(a.disc/'STARTUP/LOGO640.TIM')
    refs=[logo[:,::2],logo[:,1::2]]
    with tempfile.TemporaryDirectory(prefix='hybrid-r93-') as d:
        base=Path(d);cfg=base/'controls.cfg';cfg.write_text('renderer 0\n')
        env={**os.environ,'HYBRID_CONTROLS_CONFIG':str(cfg),'SDL_AUDIODRIVER':'dummy','HYBRID_MAX_FRAMES':'4000'}
        for name in ('HYBRID_SKIP_STARTUP','HYBRID_BOOTSTRAP_EXE'):env.pop(name,None)
        def run(skip,change,number):
            log=base/f'{number}.log'
            with log.open('w') as out:
                proc=subprocess.Popen([str(exe),'play','1'],cwd=exe.parent,env=env,stdout=out,stderr=subprocess.STDOUT)
                try:
                    win=wait_for(lambda:find(root));assert win,'no window';x.XSetInputFocus(display,win,1,0);x.XSync(display,0)
                    best=0.;found=False
                    until=time.monotonic()+35
                    while time.monotonic()<until:
                        assert proc.poll() is None,'frontend stopped'
                        im=capture(win)
                        if im is not None:
                            if not skip:found=np.array_equal(im,warning)
                            else:
                                for ref in refs:
                                    equal=np.all(im==ref,axis=-1); colored=np.any(ref!=0,axis=-1)
                                    best=max(best,float(equal[colored].mean()))
                                    if equal.mean()>.96 and equal[colored].mean()>.98 and np.count_nonzero(np.any(im!=0,axis=-1)&~colored)>10:
                                        found=True;break
                        if found:break
                        time.sleep(.04)
                    assert found,f'intro frame not observed; best logo colored match {best:.4f}'
                    s=log.read_text();assert ('Skip Intro: direct P69.EXE boot' in s)==skip
                    if skip:
                        assert 'Playing MJPEG' not in s and 'WARNING.TIM' not in s and 'SPS.TIM' not in s and 'COPYRITE.TIM' not in s
                        assert 'Hybrid Version 5.877' in s
                        print(f'ON: authentic logo and scrolling text observed, colored match {best:.4%}; no bootstrap intro reads',flush=True)
                    else:
                        assert 'WARNING.TIM' in s;print('OFF: original warning TIM pixel-perfect in SDL',flush=True)
                    if change is not None:
                        tap('F12');time.sleep(.2)
                        for k in ('Up','Up','Return','Right' if change else 'Left'):
                            tap(k);time.sleep(.15)
                        assert wait_for(lambda:f'skip_intro {int(change)}\n' in cfg.read_text(),5),'menu did not persist option'
                        tap('F12');time.sleep(.15);print(f'F12 setting saved: {int(change)}',flush=True)
                finally:
                    tap('Escape')
                    try:proc.wait(5)
                    except subprocess.TimeoutExpired:proc.terminate();proc.wait(5)
                    print(log.read_text()[-2200:],flush=True)
            assert proc.returncode==0,proc.returncode
        run(False,True,1);run(True,False,2);run(False,None,3)
    print('PASS: legacy default, F12 toggle, restart with crawl retained, F12 toggle off, original startup restored')
if __name__=='__main__':main()
