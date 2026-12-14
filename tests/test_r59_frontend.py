#!/usr/bin/env python3
"""Real SDL input smoke test (Linux/X11, libX11/libXtst, owner assets).
Run in an isolated display: xvfb-run -a python3 tests/test_r59_frontend.py
    /absolute/path/to/bin/hybrid_pc_gcc classic
The game executable must resolve its own owner-provided game assets.
No synthetic SDL hook, production flags, or game files are added by this test.
"""
import argparse
import ctypes as C
import os
from pathlib import Path
import subprocess
import tempfile
import time

x = C.CDLL('libX11.so.6')
t = C.CDLL('libXtst.so.6')
D, W = C.c_void_p, C.c_ulong
for lib, name, args, ret in [
    (x,'XOpenDisplay',[C.c_char_p],D), (x,'XDefaultRootWindow',[D],W),
    (x,'XQueryTree',[D,W,C.POINTER(W),C.POINTER(W),C.POINTER(C.POINTER(W)),C.POINTER(C.c_uint)],C.c_int),
    (x,'XFetchName',[D,W,C.POINTER(C.c_char_p)],C.c_int), (x,'XFree',[C.c_void_p],C.c_int),
    (x,'XSetInputFocus',[D,W,C.c_int,C.c_ulong],C.c_int), (x,'XSync',[D,C.c_int],C.c_int),
    (x,'XStringToKeysym',[C.c_char_p],W), (x,'XKeysymToKeycode',[D,W],C.c_ubyte),
    (t,'XTestFakeKeyEvent',[D,C.c_uint,C.c_int,C.c_ulong],C.c_int),
]:
    f=getattr(lib,name); f.argtypes=args; f.restype=ret

display=x.XOpenDisplay(None)
assert display, 'isolated X11 display required'
root=x.XDefaultRootWindow(display)

def find(win):
    name=C.c_char_p()
    if x.XFetchName(display,win,C.byref(name)) and name.value:
        b=name.value; x.XFree(name)
        if b.startswith(b'Hybrid'): return win
    r,p,kids,n=W(),W(),C.POINTER(W)(),C.c_uint()
    if x.XQueryTree(display,win,C.byref(r),C.byref(p),C.byref(kids),C.byref(n)):
        children=[kids[i] for i in range(n.value)]
        if kids: x.XFree(kids)
        for child in children:
            hit=find(child)
            if hit: return hit
    return None

def key(name,down):
    code=x.XKeysymToKeycode(display,x.XStringToKeysym(name.encode()))
    assert code and t.XTestFakeKeyEvent(display,code,down,0)
    x.XSync(display,0)

def tap(name):
    key(name,1); key(name,0)

def wait_for(pred,seconds=10):
    until=time.monotonic()+seconds
    while time.monotonic()<until:
        v=pred()
        if v: return v
        time.sleep(.03)
    return None

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('exe',type=Path); p.add_argument('mode',choices=['classic','modern'])
    p.add_argument('--negative-classic',action='store_true',help='Expect the R58 shortcut bug')
    p.add_argument('--old-save-exe',type=Path,help='Create a compatible save with an older Modern-control executable first')
    a=p.parse_args(); exe=a.exe.resolve(); move='Up' if a.mode=='classic' else 'w'
    assert not a.negative_classic or a.mode=='classic'
    with tempfile.TemporaryDirectory(prefix='hybrid-r59-input-') as d:
        base=Path(d); cfg=base/'controls.cfg'; save=Path(str(cfg)+'.quicksave'); log=base/'frontend.log'
        def run(binary,mode,scenario):
            cfg.write_text(f'options {0 if mode=="classic" else 65536}\nrenderer 0\n')
            env={**os.environ,'HYBRID_GL_AUDIT':'1','HYBRID_CONTROLS_CONFIG':str(cfg),'SDL_AUDIODRIVER':'dummy','HYBRID_MAX_FRAMES':'1200'}
            with log.open('w') as out:
                proc=subprocess.Popen([str(binary)],cwd=binary.parent,stdout=out,stderr=subprocess.STDOUT,env=env)
                try:
                    win=wait_for(lambda:find(root)); assert win,'missing SDL window'
                    x.XSetInputFocus(display,win,1,0); x.XSync(display,0); time.sleep(1.2)
                    scenario()
                finally:
                    key(move,0); tap('Escape')
                    try: proc.wait(4)
                    except subprocess.TimeoutExpired: proc.terminate(); proc.wait()
                    print(log.read_text()[-1800:])
        if a.old_save_exe:
            def old_save():
                # Old frontend polls keyboard state rather than retaining a tap.
                key('F5',1); time.sleep(.25); key('F5',0)
                assert wait_for(save.exists),'old save missing: '+log.read_text()
            run(a.old_save_exe.resolve(),'modern',old_save)
        def scenario():
            if not a.old_save_exe:
                key(move,1); tap('F5')
                if a.negative_classic:
                    time.sleep(.7); assert not save.exists(),'baseline unexpectedly saved'; return
                assert wait_for(save.exists),'save missing: '+log.read_text()
            # Open and close F12 while guest movement remains held. The guest
            # release gate must not swallow the host Quickload action.
            key(move,1); tap('F12'); time.sleep(.25); tap('F12'); time.sleep(.25)
            tap('F9'); assert wait_for(lambda:'Quickload restored' in log.read_text()),log.read_text()
            key(move,0); time.sleep(.2); tap('F9')
            assert wait_for(lambda:log.read_text().count('Quickload restored')==2),log.read_text()
        run(exe,a.mode,scenario)
    print(a.mode, 'negative R58 control PASS' if a.negative_classic else 'SDL Quickload PASS, including menu release gate and repeated loads')
if __name__=='__main__': main()
