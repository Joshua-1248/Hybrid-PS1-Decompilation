#!/usr/bin/env python3
"""Export verified static guarded jump table leads for M2C. Draft output only."""
import argparse, json, subprocess, sys, tempfile, concurrent.futures
from pathlib import Path
from hybrid_match import Retail, words, fields
from hybrid_switch import named_tables,find_dispatches
from hybrid_m2c_batch import export,ROOT

def export_switch(rt,r,ds):
    asm,aliases,unsupported=export(rt,r); lines=asm.splitlines(); result=lines[:2]; ws=words(rt.bytes(r)); pos=r['start']; changes={}; labels=set(); tables=[]
    for d in ds.values():
        if not all(r['start']<=e<r['end'] for e in d['entries']):continue
        name='jtbl_%08X'%d['table']; guard=d['guard_pc']; hi=next(a for a in (guard+12,guard+16) if fields(ws[(a-pos)//4])[0]==15); lo=guard+24
        changes[hi]=lambda line,name=name: line.rsplit(',',1)[0]+', %hi('+name+')'
        changes[lo]=lambda line,name=name: line.split(',',1)[0]+', %lo('+name+')('+line.split('(')[-1]
        labels.update(d['entries']);tables.append((name,d['entries']))
    pc=pos
    for line in lines[2:]:
        if line.endswith(':'):continue
        if pc!=pos and (f'.L{pc:08X}:' in lines or pc in labels):result.append(f'.L{pc:08X}:')
        result.append(changes[pc](line) if pc in changes else line);pc+=4
    result.append('.section .rodata')
    for name,entries in tables:
        result.append(name+':');result.extend('    .word '+(r['name'] if a==pos else f'.L{a:08X}') for a in entries)
    return '\n'.join(result)+'\n',aliases,unsupported

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--baserom',required=True);p.add_argument('--layout',required=True);p.add_argument('--out',type=Path,required=True);a=p.parse_args();rt=Retail(a.baserom,a.layout);ts=named_tables(rt);a.out.mkdir(parents=True,exist_ok=False);jobs=[]
    for r in rt.rows:
        if r['kind']!='asm':continue
        ds=find_dispatches(words(rt.bytes(r)),r['start'],ts,rt.code)
        if ds: jobs.append((r,ds))
    def one(item):
        r,ds=item;n=r['name'];asm,aliases,unsupported=export_switch(rt,r,ds); res={'name':n,'size':r['end']-r['start'],'switches':len(ds),'unsupported_words':unsupported,'status':'failed'}
        with tempfile.TemporaryDirectory() as t:
            f=Path(t)/'input.s';f.write_text(asm)
            try:
                p=subprocess.run([sys.executable,str(ROOT/'third_party/m2c-master/m2c.py'),'-t','mips-gcc-c','--stop-on-error',str(f)],capture_output=True,text=True,timeout=60);res['returncode']=p.returncode
                if p.returncode==0 and n in p.stdout and 'Error:' not in p.stdout:
                    (a.out/(n+'.c')).write_text('/* Unverified M2C switch-aware draft. */\n'+p.stdout);(a.out/(n+'.symbols.json')).write_text(json.dumps(aliases,indent=2)+'\n');res['status']='partial' if unsupported or 'M2C_ERROR' in p.stdout else 'draft'
                else:res['diagnostic']=(p.stderr+'\n'+p.stdout)[-3000:]
            except subprocess.TimeoutExpired:res['diagnostic']='timeout'
        return res
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool: results=list(pool.map(one,jobs))
    (a.out/'summary.json').write_text(json.dumps(results,indent=2)+'\n');print([(x['name'],x['status']) for x in results])
if __name__=='__main__':main()
