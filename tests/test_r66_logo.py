#!/usr/bin/env python3
"""Compare early original JP text crawl with its original 640x240 background.
Use a direct P69 boot, not the startup executable (separate SDL test covers it).
This is a bounded checkpoint, not proof of the full text crawl or timing.
"""
import argparse, os, subprocess, tempfile, struct
from pathlib import Path
import numpy as np

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('exe',type=Path);p.add_argument('disc',type=Path);a=p.parse_args()
    b=(a.disc/'STARTUP/LOGO640.TIM').read_bytes()
    magic,mode,size,x,y,w,h=struct.unpack_from('<III4H',b)
    assert (magic,mode,size,w,h,len(b))==(16,2,307212,640,240,307220)
    t=np.frombuffer(b[20:],'<u2').reshape(h,w)
    ref=np.stack([(((t>>s)&31)<<3)|(((t>>s)&31)>>2) for s in (0,5,10)],-1).astype(np.uint8)
    with tempfile.TemporaryDirectory(prefix='hybrid-r66-logo-') as tmp:
        f=Path(tmp)/'frame.ppm'; env={**os.environ,'HYBRID_SKIP_STARTUP':'1'};env.pop('HYBRID_BOOTSTRAP_EXE',None)
        r=subprocess.run([str(a.exe.resolve()),'boot','150000000','--frame',str(f)],env=env,capture_output=True,text=True,timeout=120)
        print(r.stderr);print(r.stdout)
        assert r.returncode==1 and 'instruction budget' in r.stderr, 'Unexpected guest stop'
        data=f.read_bytes();head=f'P6\n{w} {h}\n255\n'.encode();assert data.startswith(head) and len(data)==len(head)+w*h*3
        actual=np.frombuffer(data[len(head):],np.uint8).reshape(h,w,3)
        matching=np.all(actual==ref,axis=-1);colored=np.any(ref!=0,axis=-1)
        print(f'All pixels exact: {matching.mean():.6%}; nonblack original pixels exact: {matching[colored].mean():.6%}')
        assert matching.mean()>.99 and matching[colored].mean()>.99
        assert np.any(actual!=ref), 'Expected early crawl text overlay'
        print('PASS: original LOGO640 background visible underneath early crawl')
if __name__=='__main__':main()
