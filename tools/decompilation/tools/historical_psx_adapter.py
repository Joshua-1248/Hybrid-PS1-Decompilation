#!/usr/bin/env python3
"""Authenticated historical compiler adapter. Experimental MASPSX/Clang assembler path.
Never substitutes modern C compilation for failed historical cc1 execution.
"""
import argparse, hashlib, json, os, re, shutil, subprocess, sys, tempfile
from pathlib import Path
from hybrid_match import elf_function

CC1_SHA='0359379289db8e3904b8ed3b25b422ca631c8d71ab2f543d533c39ed2967764f'
ROOT=Path(__file__).resolve().parents[1]

def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def ident(s):
    if not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*',s): raise ValueError('invalid symbol: '+s)
    return s

def address(s):
    n=int(s,0) if isinstance(s,str) else s
    if type(n) is not int or not 0<=n<=0xffffffff: raise ValueError('invalid 32-bit address')
    return n

def command(argv, *, data=None, out=None):
    print('+',repr([str(a) for a in argv]),flush=True)
    r=subprocess.run([str(a) for a in argv],input=data,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=False,timeout=30)
    if r.stderr: sys.stderr.buffer.write(r.stderr)
    if r.returncode: raise RuntimeError(f'command failed ({r.returncode}): {argv[0]}')
    if out is not None: Path(out).write_bytes(r.stdout)
    return r.stdout

def authenticate(p):
    p=Path(p).resolve(strict=True)
    if sha(p)!=CC1_SHA: raise ValueError('cc1 SHA-256 mismatch; historical compiler refused')
    return p

def runner_candidates():
    if os.environ.get('HYBRID_I386_RUNNER'):
        return [[os.environ['HYBRID_I386_RUNNER']]]
    runners=[[]]
    for n in ('qemu-i386','qemu-i386-static'):
        p=shutil.which(n)
        if p: runners.append([p])
    return runners

def probe(cc1, directory):
    cc1=authenticate(cc1)
    d=Path(directory); d.mkdir(parents=True,exist_ok=True)
    i=d/'probe.i'; i.write_text('int hybrid_probe(int x) { return x + 3; }\n')
    result={'cc1_sha256':sha(cc1),'attempts':[],'passed':False,'scope':'historical cc1 execution only; not matching C'}
    for runner in runner_candidates():
        asm=d/'probe.s'; asm.unlink(missing_ok=True)
        entry={'runner':runner}
        try:
            p=subprocess.run([*runner,str(cc1),'-quiet','-O2',str(i),'-o',str(asm)],capture_output=True,text=True,timeout=15)
            entry.update(returncode=p.returncode,stderr=p.stderr,stdout=p.stdout)
            if p.returncode==0 and asm.is_file() and 'hybrid_probe' in asm.read_text():
                result.update(passed=True,runner=runner,assembly_sha256=sha(asm)); result['attempts'].append(entry); break
        except (OSError,subprocess.TimeoutExpired) as e: entry['error']=str(e)
        result['attempts'].append(entry)
    return result

def preprocess(source, output):
    command([os.environ.get('CLANG','clang'),'--target=mipsel-none-elf','-march=mips1','-mabi=32','-ffreestanding','-std=gnu89','-E','-P',str(source),'-o',str(output)])

def aliases(source):
    f=source.with_suffix('.symbols.json')
    if not f.exists(): return {}
    raw=json.loads(f.read_text())
    if not isinstance(raw,dict): raise ValueError('symbol map must be an object')
    return {ident(k):address(v) for k,v in raw.items()}

def assemble_and_link(assembly, elf, symbol, target, *, aspsx='2.86', g=0, alias=None):
    ident(symbol); target=address(target)
    if target%4 or not 0x80010000<=target<0x800da800: raise ValueError('invalid Japanese code address')
    if not re.fullmatch(r'\d+\.\d+',aspsx) or not 0<=g<=65535: raise ValueError('invalid ASPSX version or G value')
    alias=alias or {}
    if symbol in alias: raise ValueError('target may not be overridden by symbol map')
    elf=Path(elf).resolve(); elf.parent.mkdir(parents=True,exist_ok=True)
    if elf.exists(): raise ValueError('refusing existing ELF')
    mas=Path(os.environ.get('HYBRID_MASPSX',str(ROOT/'third_party/maspsx/maspsx.py'))).resolve(strict=True)
    processed=elf.with_suffix('.processed.s'); obj=elf.with_suffix('.o'); script=elf.with_suffix('.ld'); tmp=elf.with_suffix('.pending.elf')
    # No raw instruction substitution or retail bytes used in this pipeline.
    command([sys.executable,mas,'--force-stdin','--aspsx-version='+aspsx,'-G'+str(g)],data=Path(assembly).read_bytes(),out=processed)
    assembler=os.environ.get('HYBRID_MIPS_AS') or shutil.which('mipsel-linux-gnu-as')
    if assembler:
        command([assembler,'-EL','-mips1','-32','-G0','-o',obj,processed]); backend='GNU as'
    else:
        command([os.environ.get('CLANG','clang'),'--target=mipsel-none-elf','-march=mips1','-mabi=32','-mno-abicalls','-fno-pic','-c',processed,'-o',obj]); backend='Clang integrated assembler (experimental)'
    lines=[f'{ident(k)} = 0x{address(v):08x};' for k,v in sorted(alias.items())]
    lines += [f'SECTIONS {{ .text 0x{target:08x} : SUBALIGN(4) {{ *(.text.{symbol}) *(.text .text.*) }} }}']
    script.write_text('\n'.join(lines)+'\n')
    try:
        command([os.environ.get('LD_LLD','ld.lld'),'-m','elf32ltsmip','--entry='+symbol,'--no-undefined','-T',script,obj,'-o',tmp])
        actual,body=elf_function(tmp,symbol)
        if actual!=target: raise ValueError('function linked at wrong address; isolate translation unit')
        tmp.replace(elf)
    finally: tmp.unlink(missing_ok=True)
    return {'backend':backend,'maspsx_sha256':sha(mas),'aspsx_version':aspsx,'g':g,'function_address':hex(actual),'function_size':len(body),'function_sha256':hashlib.sha256(body).hexdigest(),'symbol_map':alias}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--cc1',default=os.environ.get('HYBRID_CC1'))
    p.add_argument('--probe',type=Path,help='write preflight JSON to this path')
    p.add_argument('--source',type=Path); p.add_argument('--elf',type=Path); p.add_argument('--symbol'); p.add_argument('--address',type=address)
    p.add_argument('--aspsx-version',default='2.86'); p.add_argument('--small-data',type=int,default=0)
    p.add_argument('flags',nargs=argparse.REMAINDER); a=p.parse_args()
    if not a.cc1: p.error('set HYBRID_CC1 or --cc1 to the authenticated binary')
    cc1=authenticate(a.cc1)
    if a.probe:
        a.probe.parent.mkdir(parents=True,exist_ok=True)
        with tempfile.TemporaryDirectory() as t: result=probe(cc1,t)
        a.probe.write_text(json.dumps(result,indent=2)+'\n'); print(json.dumps(result,indent=2)); return 0 if result['passed'] else 1
    if any(x is None for x in (a.source,a.elf,a.symbol,a.address)): p.error('source, elf, symbol and address required')
    ident(a.symbol); source=a.source.resolve(strict=True); elf=a.elf.resolve(); elf.parent.mkdir(parents=True,exist_ok=True)
    if elf.exists(): raise ValueError('refusing existing ELF')
    result={'scope':'experimental authenticated cc1 candidate pipeline; no automatic matching-C promotion','source_sha256':sha(source),'cc1_sha256':sha(cc1),'stage':'preflight'}
    report=elf.with_suffix('.provenance.json')
    try:
        with tempfile.TemporaryDirectory() as t: pre=probe(cc1,t)
        result['preflight']=pre
        if not pre['passed']: raise RuntimeError('historical compiler execution unavailable; no modern compiler fallback')
        result['stage']='preprocess'; i=elf.with_suffix('.i'); preprocess(source,i); result['preprocessed_sha256']=sha(i)
        result['stage']='historical cc1'; raw=elf.with_suffix('.raw.s'); raw.unlink(missing_ok=True)
        flags=a.flags[1:] if a.flags and a.flags[0]=='--' else a.flags
        result['flags']=flags
        command([*pre['runner'],cc1,'-quiet',*flags,i,'-o',raw]); result['assembly_sha256']=sha(raw)
        result['stage']='postprocess/assemble/link'; result.update(assemble_and_link(raw,elf,a.symbol,a.address,aspsx=a.aspsx_version,g=a.small_data,alias=aliases(source)))
        result['stage']='complete'; return 0
    except (OSError,ValueError,RuntimeError,subprocess.TimeoutExpired) as e:
        result['error']=str(e); print(str(e),file=sys.stderr); return 1
    finally: report.write_text(json.dumps(result,indent=2)+'\n')

if __name__=='__main__':
    try: raise SystemExit(main())
    except (OSError,ValueError,RuntimeError,subprocess.TimeoutExpired) as e: print(str(e),file=sys.stderr); raise SystemExit(1)
