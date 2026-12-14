#!/usr/bin/env python3
"""Synthetic audio fixtures only; no original music is distributed."""
import pathlib, tempfile, shutil, subprocess, wave, struct
root=pathlib.Path(__file__).resolve().parents[1]
for compiler in ('gcc','clang'):
    with tempfile.TemporaryDirectory(prefix='hybrid music test ') as temp:
        base=pathlib.Path(temp); project=base/'project'; (project/'bin').mkdir(parents=True); (project/'music').mkdir(); (project/'bin/music').mkdir(); other=base/'other'; other.mkdir()
        exe=project/'bin'/f'hybrid_pc_{compiler}'; shutil.copy2(root/'bin'/exe.name,exe)
        def check(code,count):
            r=subprocess.run([str(exe),'music-check'],cwd=other,capture_output=True,text=True,timeout=10)
            assert r.returncode==code and f'{count}/5 Red Book tracks validated' in r.stdout,(r.returncode,r.stdout,r.stderr)
            return r.stdout
        def wav(path,rate=44100):
            with wave.open(str(path),'wb') as w:
                w.setnchannels(2);w.setsampwidth(2);w.setframerate(rate);w.writeframes(b'\0'*2352)
        def track(n):return f'{n:02}-Track{n:02}.wav'
        check(2,0)
        for n in range(2,7): wav(project/'music'/track(n))
        assert '588 stereo frames' in check(0,5)
        p=project/'music'/track(2); data=p.read_bytes(); p.write_bytes(data[:-4]); check(2,4)
        wav(p,48000);check(2,4)
        wav(project/'bin/music'/track(2));check(2,4) # no fallback on malformed primary
        p.unlink(); assert '/bin/music/' in check(0,5)
        for n in range(3,7): shutil.move(project/'music'/track(n),project/'bin/music'/track(n))
        check(0,5)
        # Odd-size RIFF metadata and its padding should not break parsing.
        p=project/'bin/music'/track(2); data=p.read_bytes(); payload=data[12:]+b'JUNK'+struct.pack('<I',3)+b'abc\0';p.write_bytes(b'RIFF'+struct.pack('<I',len(payload)+4)+b'WAVE'+payload);check(0,5)
        dev=project/'build'/compiler;dev.mkdir(parents=True);shutil.copy2(exe,dev/'hybrid_pc');exe=dev/'hybrid_pc';check(0,5)
        shutil.copy2(exe,project/'hybrid_pc');exe=project/'hybrid_pc';check(0,5)
        print(f'{compiler}: 10/10 music checks passed')
