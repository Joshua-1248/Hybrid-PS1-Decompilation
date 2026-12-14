#!/usr/bin/env python3
"""Generate unverified M2C drafts from authenticated Hybrid retail ranges."""
import argparse, concurrent.futures, json, re, subprocess, sys, tempfile
from pathlib import Path
from hybrid_match import Retail, words, fields, target, disasm
ROOT=Path(__file__).resolve().parents[1]
def export(retail,r):
    start,end=r['start'],r['end']; name=r['name']; lines=['.text',f'glabel {name}']; aliases={}; unsupported=[]
    ws=words(retail.bytes(r)); labels={target(start+4*i,w) for i,w in enumerate(ws)}
    for i,w in enumerate(ws):
        pc=start+4*i; op,s,t,d,sh,f,imm=fields(w); dest=target(pc,w)
        if pc!=start and pc in labels: lines.append(f'.L{pc:08X}:')
        text=disasm(pc,w)
        if dest is not None:
            if start<=dest<end: label=name if dest==start else f'.L{dest:08X}'
            else:
                row=retail.by_start.get(dest); label=row['name'] if row and re.fullmatch(r'[A-Za-z_]\w*',row['name']) else f'func_{dest:08X}'
                aliases[label]=hex(dest)
            text=text.replace(f'0x{dest:08x}',label)
        if (op==18 and s not in (0,2,4,6)) or text.startswith(('special_','op_','regimm_','cop')):
            unsupported.append(hex(pc)); text=f'.word 0x{w:08x}'
        lines.append('    '+text)
    return '\n'.join(lines)+'\n',aliases,unsupported

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--baserom',required=True);p.add_argument('--layout',required=True);p.add_argument('--out',type=Path,required=True);p.add_argument('--jobs',type=int,default=4);p.add_argument('--limit',type=int,default=20);p.add_argument('--function',action='append');a=p.parse_args();retail=Retail(a.baserom,a.layout);a.out.mkdir(parents=True,exist_ok=True)
    rows=[retail.section(x) for x in a.function] if a.function else sorted((r for r in retail.rows if r['kind']=='asm' and r['start']<0x8006c000 and r['end']-r['start']>=200),key=lambda r:r['end']-r['start'])[:a.limit]
    def run(r):
        name=r['name']; asm,aliases,unsupported=export(retail,r); result={'name':name,'address':hex(r['start']),'size':r['end']-r['start'],'unsupported_words':unsupported,'external_calls':aliases,'status':'failed'}
        with tempfile.TemporaryDirectory() as tmp:
            s=Path(tmp)/'input.s';s.write_text(asm)
            try:
                proc=subprocess.run([sys.executable,str(ROOT/'third_party/m2c-master/m2c.py'),'-t','mips-gcc-c','--stop-on-error',str(s)],capture_output=True,text=True,timeout=40)
                result['returncode']=proc.returncode
                if proc.returncode==0 and proc.stdout.strip() and 'Error:' not in proc.stdout and name in proc.stdout:
                    (a.out/(name+'.c')).write_text('/* Unverified M2C draft; not matching C. */\n'+proc.stdout);(a.out/(name+'.symbols.json')).write_text(json.dumps(aliases,indent=2)+'\n');result['status']='partial' if unsupported or 'M2C_ERROR' in proc.stdout else 'draft'
                else:result['diagnostic']=(proc.stderr+'\n'+proc.stdout)[-2000:]
            except subprocess.TimeoutExpired:result['diagnostic']='timeout'
        return result
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool: results=list(pool.map(run,rows))
    (a.out/'summary.json').write_text(json.dumps(results,indent=2)+'\n');print(json.dumps({'attempted':len(results),'drafts':sum(x['status']=='draft' for x in results),'partial':sum(x['status']=='partial' for x in results),'bytes_drafted':sum(x['size'] for x in results if x['status'] in ('draft','partial'))},indent=2))
if __name__=='__main__':main()
