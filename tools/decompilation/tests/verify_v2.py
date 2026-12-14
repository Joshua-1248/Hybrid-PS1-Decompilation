#!/usr/bin/env python3
"""Synthetic and authenticated-retail checks for v2. No proprietary output bundled."""
import argparse, collections, csv, ctypes, json, random, shutil, subprocess, sys, tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
import hybrid_symbolic as sym
import hybrid_region_xrefs as xr
from hybrid_match import Retail, words, target, BASE, run_matrix, write_json

def R(s,t,d,f,sh=0): return (s<<21)|(t<<16)|(d<<11)|(sh<<6)|f
def I(op,s,t,i): return (op<<26)|(s<<21)|(t<<16)|(i&65535)
JR=0x03e00008

def main():
    p=argparse.ArgumentParser(); p.add_argument('--baserom',required=True); p.add_argument('--layout',required=True); p.add_argument('--european',required=True); p.add_argument('--out',required=True); a=p.parse_args()
    rt=Retail(a.baserom,a.layout); tests=[]
    def check(name,condition):
        assert condition,name; tests.append(name)
    def rejected(ws):
        try: sym.reconstruct(ws); return False
        except ValueError: return True
    check('return delay slot executed',sym.eval_expr(sym.reconstruct([JR,I(9,4,2,-1)]),[0,0,0,0])==0xffffffff)
    check('unknown register rejected',rejected([JR,R(8,0,2,33)]))
    check('load rejected',rejected([I(35,4,2,0),JR,0]))
    check('store rejected',rejected([I(43,4,5,0),JR,0]))
    check('callee-saved write rejected',rejected([I(9,4,16,1),JR,I(9,0,2,0)]))
    check('signed trapping add rejected',rejected([JR,R(4,5,2,32)]))
    check('branch rejected',rejected([I(4,4,5,1),JR,0]))
    check('undefined return rejected',rejected([JR,0]))
    check('v1 output rejected',rejected([I(9,0,3,1),JR,I(9,0,2,0)]))
    check('zero register immutable',sym.eval_expr(sym.reconstruct([I(9,4,0,1),JR,I(9,0,2,0)]),[123,0,0,0])==0)
    # Exercise actual compiled C with a separately implemented numeric oracle.
    rng=random.Random(174); cases=[([JR,R(4,5,2,f)],f) for f in (33,35,36,37,38,39,42,43)]
    cases += [([JR,R(5,4,2,f)],f) for f in (4,6,7)]
    cases += [([I(9,4,8,-17),R(8,5,9,38),R(0,9,10,3,7),JR,R(10,6,2,33)],'chain')]
    cases += [([R(4,5,8,42),JR,R(0,8,2,0,31)],'shift_cmp')]
    cases += [([JR,I(11,4,2,-1)],'sltiu')]
    mask=2**32-1
    def signed(x): return ctypes.c_int32(x).value
    def oracle(f,a,b,c):
        if f=='chain': return (signed(((a-17)&mask)^b)>>7)+c
        if f=='shift_cmp': return int(signed(a)<signed(b))<<31
        if f=='sltiu': return int(a<mask)
        return {33:lambda:a+b,35:lambda:a-b,36:lambda:a&b,37:lambda:a|b,38:lambda:a^b,39:lambda:~(a|b),42:lambda:int(signed(a)<signed(b)),43:lambda:int(a<b),4:lambda:a<<(b%32),6:lambda:a>>(b%32),7:lambda:signed(a)>>(b%32)}[f]()
    with tempfile.TemporaryDirectory() as td:
        d=Path(td); count=0; compilers=[]
        for cc in ('gcc','clang'):
            if not shutil.which(cc): continue
            compilers.append(cc)
            for style in ('inline','ssa'):
                for idx,(ws,op) in enumerate(cases):
                    e=sym.reconstruct(ws); src=d/'candidate.c'; lib=d/f'{cc}_{style}_{idx}.so'; src.write_text(sym.c_source(e,'candidate',style)); subprocess.run([cc,'-O2','-shared','-fPIC','-fsanitize=undefined','-fsanitize-undefined-trap-on-error',str(src),'-o',str(lib)],check=True,capture_output=True)
                    # Clang shared objects may need UBSan runtime not loaded by Python; use trap mode instead.
                    f=ctypes.CDLL(str(lib)).candidate; f.argtypes=[ctypes.c_uint32]*4; f.restype=ctypes.c_uint32
                    edge=[0,1,31,32,63,0x7fffffff,0x80000000,mask]
                    for x,y in [(x,y) for x in edge for y in edge]+[(rng.getrandbits(32),rng.getrandbits(32)) for _ in range(64)]:
                        z=rng.getrandbits(32); expected=oracle(op,x,y,z)&mask
                        assert f(x,y,z,0)==expected==sym.eval_expr(e,[x,y,z,0]); count+=1
        check('compiled arithmetic and edge cases',count>0)
        ev=sym.field_evidence([I(9,4,8,16),I(35,8,8,4),I(35,8,2,8),I(35,8,2,12),JR,0],BASE)['accesses']
        check('argument offset propagation',ev[0]['origin']=='arg0' and ev[0]['origin_offset']==20)
        check('load delay preserves old origin for one instruction',ev[1]['origin_offset']==24 and ev[2]['origin']=='unknown')
        ev=sym.field_evidence([I(4,4,0,2),I(35,4,2,4),0,I(35,4,2,8),JR,0],BASE)['accesses']
        check('branch delay slot retained and join provenance cleared',ev[0]['origin']=='arg0' and ev[1]['origin']=='unknown')
        ev=sym.field_evidence([I(15,0,8,0x800a),I(9,8,8,-16),I(43,8,4,4),JR,0],BASE)['accesses']
        check('global high/low signed address',ev[0]['origin']=='absolute' and ev[0]['origin_offset']==0x8009fff4)
        s=sym.scan(rt,d/'scan'); check('all unmatched ranges visited',s['ranges']==256 and s['generated_ranges']==0)
        check('retail memory evidence count',s['memory_accesses']==14807 and s['argument_relative_accesses']==98)
        # Known matched leaves are controls, never promotions.
        controls=[]
        config=Path(__file__).resolve().parents[1]/'tools'/'clang_diagnostic_matrix.json'
        if shutil.which('clang') and shutil.which('ld.lld'):
            for name in ('auto_leaf_8004cdb8','getclut'):
                r=rt.section(name); e=sym.reconstruct(words(rt.bytes(r))); src=d/f'{name}.c'; src.write_text(sym.c_source(e,'candidate','inline'))
                result=run_matrix(rt,r,src,'candidate',config,d/name,4,30)
                controls.append(dict(name=name,profiles=result['profiles'],status_counts=result['status_counts'],repeated_exact=sum(x['passed'] for x in result['exact_repeats'])))
            check('constant control reproduces retail',controls[0]['repeated_exact']>0)
        es=xr.read_eu(a.european); rows,evidence,n=xr.correlate(rt,es)
        check('retail unique aligned caller count',n==884)
        check('retail paired call count',len(evidence)==3081)
        for v in evidence:
            j=int(v['jp_callsite'],16); e=int(v['eu_callsite'],16); jw=words(rt.payload[j-BASE:j-BASE+4])[0]; ew=es[(e-BASE)//4]
            assert jw>>26==ew>>26==3 and target(j,jw)==int(v['jp_callee'],16) and target(e,ew)==int(v['eu_callee'],16)
        check('all paired call targets independently decoded',True)
        check('multi-caller unmatched leads count',sum(r['kind']=='asm' and r['status']=='multi_caller_lead' for r in rows)==38)
        check('all source caller votes agree with independent anchor when classified',all(r['eu_address']==r['independent_whole_range_anchor'] for r in rows if r['status']=='anchor_agreement'))
        check('EU authentication rejection',bad_eu(d))
        # Force two conflicting aligned callers, both should remain marked conflict.
        old=xr.anchors
        try:
            r1,r2=[r for r in rt.rows if r['kind']=='c'][:2]; pa=r1['start']; pb=r2['start']; cal=pa; j=(3<<26)|((cal>>2)&0x3ffffff)
            def fake(rt,ew):
                yield r1,[j],0,[(3<<26)|((BASE>>2)&0x3ffffff)]
                yield r2,[j],1,[(3<<26)|(((BASE+4)>>2)&0x3ffffff)]
            xr.anchors=fake; pairs,_,_=xr.correlate(rt,[0,0]); check('conflicting address votes never silently resolved',len(pairs)==2 and all(r['status']=='conflict' for r in pairs))
        finally: xr.anchors=old
    report=dict(tests=tests,passed=len(tests),compiled_C_cases=count,host_compilers=compilers,retail_compiler_controls=controls,scope='Tools-only; no matching C promotions.')
    write_json(a.out,report); print(json.dumps(report,indent=2))

def bad_eu(d):
    f=d/'wrong'; f.write_bytes(b'wrong')
    try: xr.read_eu(f); return False
    except ValueError: return True
if __name__=='__main__': main()
