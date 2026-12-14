#!/usr/bin/env python3
"""Run launch-path checks with a user-supplied authenticated retail executable.
Use a temporary project layout, never modify the actual game directory.
"""
import pathlib, tempfile, shutil, subprocess, json, sys
root=pathlib.Path(__file__).resolve().parents[1]
retail=pathlib.Path(sys.argv[1]).resolve(strict=True)
for compiler in ('gcc','clang'):
    with tempfile.TemporaryDirectory(prefix='hybrid path test ') as tmp:
        base=pathlib.Path(tmp); project=base/'project'; (project/'bin').mkdir(parents=True); (project/'game').mkdir(); other=base/'unrelated cwd'; other.mkdir()
        exe=project/'bin'/f'hybrid_pc_{compiler}'; shutil.copy2(root/'bin'/exe.name,exe)
        def run(*args,code):
            r=subprocess.run([str(exe),*map(str,args)],cwd=other,capture_output=True,text=True,timeout=20)
            assert r.returncode==code,(compiler,args,r.returncode,r.stdout,r.stderr)
            return r
        target=project/'game'/'STARTUP'/'P69.EXE'; target.parent.mkdir()
        flat=project/'game'/'P69.EXE'
        (project/'game'/'SLPS_011.02').write_bytes(b'placeholder boot file')
        (project/'game'/'SYSTEM.CNF').write_text('BOOT = cdrom:\\SLPS_011.02;1\n')
        r=run(code=2); assert str(project/'bin/game/STARTUP/P69.EXE') in r.stderr and 'Cannot open executable' in r.stderr
        flat.symlink_to(retail)
        target.write_bytes(b'invalid disc image'); r=run(code=2); assert 'Executable size mismatch' in r.stderr
        target.unlink(); target.symlink_to(retail)
        r=run(code=1); boot=json.loads(r.stdout); assert boot==json.loads((root/'reports'/f'boot_{compiler}.json').read_text()),boot
        args=('call','0x8004446c','350','10','5','0')
        native=run(*args,code=0); legacy=run(retail,*args,code=0); assert json.loads(native.stdout)==json.loads(legacy.stdout)
        flat.unlink(); flat.write_bytes(b'bad legacy file')
        assert json.loads(run(*args,code=0).stdout)==json.loads(native.stdout)
        flat.unlink(); flat.symlink_to(retail); target.unlink()
        assert json.loads(run(*args,code=0).stdout)==json.loads(native.stdout)
        target.symlink_to(retail); flat.unlink()
        target.unlink(); target.symlink_to(target.parent/'missing.exe'); flat.symlink_to(retail)
        r=run(code=2); assert str(target) in r.stderr
        target.unlink(); target.symlink_to(retail); flat.unlink()
        # The development-build layout resolves the same root.
        dest=project/'build'/compiler; dest.mkdir(parents=True); shutil.copy2(exe,dest/'hybrid_pc'); exe=dest/'hybrid_pc'
        assert json.loads(run(*args,code=0).stdout)==json.loads(native.stdout)
        # A flat executable at the project root also works.
        shutil.copy2(exe,project/'hybrid_pc'); exe=project/'hybrid_pc'; assert json.loads(run(*args,code=0).stdout)==json.loads(native.stdout)
        # Reproduce the user's actual layout and check both valid and invalid copies.
        exe=project/'bin'/f'hybrid_pc_{compiler}'
        inner=project/'bin/game/STARTUP/P69.EXE'; inner.parent.mkdir(parents=True)
        target.unlink(); inner.symlink_to(retail)
        assert json.loads(run(*args,code=0).stdout)==json.loads(native.stdout)
        assert json.loads(run(code=1).stdout)==boot
        target.symlink_to(retail); inner.unlink(); inner.write_bytes(b'bad')
        assert 'Executable size mismatch' in run(code=2).stderr
        data=bytearray(retail.read_bytes()); data[-1]^=1; inner.write_bytes(data)
        r=run(code=2); assert 'SHA-256 verification failed' in r.stderr and 'Actual:' in r.stderr and 'Expected:' in r.stderr and str(inner) in r.stderr
        inner.unlink(); inner.symlink_to(retail)
        target.unlink(); target.write_bytes(b'bad root')
        assert json.loads(run(*args,code=0).stdout)==json.loads(native.stdout)
        inner.unlink(); inner.symlink_to(inner.parent/'missing.exe'); target.unlink(); target.symlink_to(retail)
        assert 'Cannot open executable' in run(code=2).stderr
        inner.unlink(); inner.symlink_to(retail); target.unlink()
        exe=project/'build'/compiler/'hybrid_pc'
        assert json.loads(run(*args,code=0).stdout)==json.loads(native.stdout)
        # legacy bin/game/P69.EXE accepted only without canonical files
        inner.unlink(); (project/'bin/game/P69.EXE').symlink_to(retail)
        assert json.loads(run(*args,code=0).stdout)==json.loads(native.stdout)
        print(f'{compiler}: 17/17 checks passed (missing canonical file, invalid canonical with valid legacy, default boot, explicit path parity, canonical priority, legacy fallback, dangling canonical rejection, development layout, flat executable layout, bin/game launch and boot, size and hash failures, bin precedence, dangling bin path rejection, development layout with bin/game, bin flat fallback)')
