#!/usr/bin/env python3
"""Retail-only Linux/X11 regression for the four original startup TIM screens.
Requires NumPy, libX11, libXtst, Xvfb, original Japanese disc files and existing
R65+ binaries. Run from any directory, e.g.:
  xvfb-run -a -s '-screen 0 800x600x24' python3 tests/test_r66_intro_tims.py \
      bin/hybrid_pc_gcc bin/game --enhanced
The executable must resolve the same complete disc tree. SDL audio is dummy;
movies are skipped only by genuine Start input. No replacement artwork, guest
patches, or test hooks. This is a presentation test, not a movie fidelity test.
"""
import argparse
import ctypes as C
import os
from pathlib import Path
import struct
import subprocess
import tempfile
import time
import numpy as np
from test_r59_frontend import x, display, root, find, key, tap, wait_for

class XImage(C.Structure):
    _fields_ = [('width', C.c_int), ('height', C.c_int), ('xoffset', C.c_int),
        ('format', C.c_int), ('data', C.c_void_p), ('byte_order', C.c_int),
        ('bitmap_unit', C.c_int), ('bitmap_bit_order', C.c_int), ('bitmap_pad', C.c_int),
        ('depth', C.c_int), ('bytes_per_line', C.c_int), ('bits_per_pixel', C.c_int),
        ('red_mask', C.c_ulong), ('green_mask', C.c_ulong), ('blue_mask', C.c_ulong)]
x.XGetImage.argtypes = [C.c_void_p, C.c_ulong, C.c_int, C.c_int, C.c_uint,
                        C.c_uint, C.c_ulong, C.c_int]
x.XGetImage.restype = C.POINTER(XImage)
x.XDestroyImage.argtypes = [C.POINTER(XImage)]
x.XDestroyImage.restype = C.c_int
# A transient SDL helper window can disappear while the shared find() helper
# recursively inspects it. Ignore only BadWindow for that X11 discovery race.
class XErrorEvent(C.Structure):
    _fields_ = [('type', C.c_int), ('display', C.c_void_p), ('resourceid', C.c_ulong),
        ('serial', C.c_ulong), ('error_code', C.c_ubyte), ('request_code', C.c_ubyte),
        ('minor_code', C.c_ubyte)]
ErrorHandler = C.CFUNCTYPE(C.c_int, C.c_void_p, C.POINTER(XErrorEvent))
x.XSetErrorHandler.argtypes = [ErrorHandler]
x.XSetErrorHandler.restype = C.c_void_p
@ErrorHandler
def xerror(dpy, event):
    if event.contents.error_code != 3:
        os.write(2, f'Unexpected X11 error: {event.contents.error_code}\n'.encode())
        os._exit(2)
    return 0
x.XSetErrorHandler(xerror)

def capture(win):
    p = x.XGetImage(display, win, 0, 0, 320, 240, 0xffffffff, 2)
    if not p:
        return None
    try:
        i = p.contents
        assert (i.width, i.height, i.bits_per_pixel, i.byte_order) == (320, 240, 32, 0)
        assert (i.red_mask, i.green_mask, i.blue_mask) == (0xff0000, 0xff00, 0xff)
        b = C.string_at(i.data, i.bytes_per_line * i.height)
        return np.frombuffer(b, np.uint8).reshape(240, i.bytes_per_line)[:, :1280].reshape(240, 320, 4)[:, :, [2, 1, 0]]
    finally:
        x.XDestroyImage(p)

def tim_rgb(path):
    b = path.read_bytes()
    magic, mode, size, _, _, w, h = struct.unpack_from('<III4H', b)
    assert (magic, mode, size) == (16, 2, 12 + 2*w*h)
    assert len(b) == 8+size and (w,h) in ((320,240),(640,240))
    a = np.frombuffer(b[20:], '<u2').reshape(h,w)
    return np.stack([(((a >> s) & 31) << 3) | (((a >> s) & 31) >> 2) for s in (0,5,10)],-1).astype(np.uint8)

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('exe', type=Path)
    p.add_argument('disc', type=Path)
    p.add_argument('--enhanced', action='store_true', help='True Color + Window Resolution')
    p.add_argument('--timeout', type=float, default=50)
    p.add_argument('--quickload', action='store_true', help='Save the warning screen, then restore it from the visible loading TIM')
    a = p.parse_args()
    names = ('WARNING','SPS','COPYRITE','LOADING')
    refs = {}
    for n in names:
        im = tim_rgb(a.disc/'STARTUP'/f'{n}.TIM')
        refs[n] = [im] if im.shape[1] == 320 else [im[:, ::2], im[:, 1::2]]
    with tempfile.TemporaryDirectory(prefix='hybrid-r66-intro-') as tmp:
        base = Path(tmp)
        cfg = base/'controls.cfg'
        cfg.write_text(f'options {((1<<19)|(1<<23)) if a.enhanced else 0}\nrenderer 0\n')
        env = {**os.environ, 'HYBRID_CONTROLS_CONFIG': str(cfg), 'SDL_AUDIODRIVER':'dummy', 'HYBRID_MAX_FRAMES':'6000'}
        env.pop('HYBRID_SKIP_STARTUP', None); env.pop('HYBRID_BOOTSTRAP_EXE', None)
        log = base/'frontend.log'
        save = Path(str(cfg)+'.quicksave')
        saved = None; load_requested = False; restored = False
        seen = {n:0.0 for n in names}; exact = {}; start = time.monotonic(); last = ''
        exe = a.exe.resolve()
        with log.open('w') as out:
            proc = subprocess.Popen([str(exe),'play','1'], cwd=exe.parent, env=env, stdout=out, stderr=subprocess.STDOUT)
            try:
                win = wait_for(lambda: find(root)); assert win, 'SDL window not found'
                x.XSetInputFocus(display, win, 1, 0); x.XSync(display, 0)
                while time.monotonic()-start < a.timeout and proc.poll() is None:
                    s = log.read_text()
                    state = next((l for l in reversed(s.splitlines()) if 'Cd readfile' in l or 'Playing MJPEG' in l or 'handoff' in l),'')
                    if state != last:
                        print(state, flush=True); last = state
                    if not load_requested and 'Playing MJPEG' in state:
                        key('Return',1); time.sleep(.15); key('Return',0)
                    im = capture(win)
                    if im is not None:
                        for n, rr in refs.items():
                            # A black frame can have a high match fraction for dark artwork;
                            # accept only complete equality, not a percentage threshold.
                            score = max(float(np.mean(np.all(im == r, axis=-1))) for r in rr)
                            seen[n] = max(seen[n],score)
                            if score == 1 and n not in exact:
                                exact[n] = time.monotonic()-start
                                print(f'{n}: exact SDL frame at {exact[n]:.2f}s', flush=True)
                    if a.quickload and 'WARNING' in exact and saved is None and not load_requested:
                        tap('F5')
                        assert wait_for(save.exists, 5), 'Quicksave failed during warning'
                        saved = save.read_bytes()
                        print('Warning screen Quicksave created', flush=True)
                    if len(exact) == len(names):
                        if not a.quickload: break
                        if not load_requested:
                            assert saved is not None
                            tap('F9'); load_requested = True
                        elif 'Quickload restored' in s and im is not None and any(np.array_equal(im,r) for r in refs['WARNING']):
                            restored = True
                            assert save.read_bytes() == saved
                            print('Quickload from visible loading TIM restored the warning frame', flush=True)
                            break
                    time.sleep(.02)
            finally:
                key('Return',0); tap('Escape')
                try: proc.wait(3)
                except subprocess.TimeoutExpired: proc.terminate(); proc.wait(3)
        print(log.read_text()[-3000:])
        print('Best exact pixel fractions:', seen)
        assert list(exact) == list(names), 'One or more original TIMs not observed in order'
        assert proc.returncode == 0, f'frontend exit {proc.returncode}'
        if a.quickload: assert restored, 'Quickload did not return to warning screen'
    print('PASS: four original startup TIMs displayed in order through real SDL; '+('enhanced' if a.enhanced else 'standard'))

if __name__ == '__main__': main()
