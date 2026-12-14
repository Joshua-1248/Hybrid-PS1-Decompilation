#!/usr/bin/env python3
"""Find JP/EU callee address leads using independently aligned caller ranges."""
import argparse, collections, csv, json, struct, sys
from pathlib import Path
from hybrid_match import Retail, SHA, EU_SHA, BASE, digest, words, shape_word, fields, target, hx, write_json

def read_eu(path):
    b=Path(path).read_bytes()
    if digest(b)!=EU_SHA or b[:8]!=b'PS-X EXE': raise ValueError('wrong EU retail executable')
    base,size=struct.unpack_from('<II',b,24)
    if base!=BASE or len(b)!=size+2048: raise ValueError('invalid EU extent')
    return words(b[2048:])

def anchors(rt,ew):
    es=[shape_word(w) for w in ew]; idx=collections.defaultdict(list)
    for i in range(len(es)-3): idx[tuple(es[i:i+4])].append(i)
    for r in rt.rows:
        if r['kind'] not in ('asm','c'): continue
        jw=words(rt.bytes(r)); js=[shape_word(w) for w in jw]
        if len(js)<8: continue
        k=min(range(len(js)-3),key=lambda k:len(idx.get(tuple(js[k:k+4]),())))
        hits=[]
        for i in idx.get(tuple(js[k:k+4]),()):
            a=i-k
            if a>=0 and a+len(js)<=len(es) and es[a:a+len(js)]==js:
                hits.append(a)
                if len(hits)>1: break
        if len(hits)==1: yield r,jw,hits[0],ew[hits[0]:hits[0]+len(jw)]

def correlate(rt,ew):
    votes=collections.defaultdict(lambda:collections.defaultdict(set)); evidence=[]; matched={}; anchor_count=0
    for r,jw,idx,other in anchors(rt,ew):
        anchor_count+=1; pa=r['start']; ea=BASE+4*idx; matched[pa]=ea
        for i,(j,e) in enumerate(zip(jw,other)):
            if j>>26!=3 or e>>26!=3: continue
            jp=target(pa+4*i,j); eu=target(ea+4*i,e)
            # Only known JP code-range starts, EU in image and aligned. EU boundary is not proven.
            if jp not in rt.by_start or rt.by_start[jp]['kind'] not in ('asm','c') or not BASE<=eu<BASE+4*len(ew): continue
            votes[jp][eu].add(pa)
            evidence.append(dict(jp_caller=hx(pa),eu_caller=hx(ea),jp_callsite=hx(pa+4*i),eu_callsite=hx(ea+4*i),jp_callee=hx(jp),eu_callee=hx(eu)))
    reverse=collections.defaultdict(set)
    for jp,choices in votes.items():
        for eu in choices: reverse[eu].add(jp)
    rows=[]
    for jp,choices in sorted(votes.items()):
        best=sorted(choices.items(),key=lambda p:(-len(p[1]),p[0]))
        for eu,callers in best:
            anchor=matched.get(jp)
            # Never resolve conflicts by vote majority alone.
            status='conflict' if len(choices)>1 or len(reverse[eu])>1 or (anchor is not None and anchor!=eu) else 'anchor_agreement' if anchor==eu else 'multi_caller_lead' if len(callers)>=2 else 'single_caller_lead'
            rows.append(dict(jp_address=hx(jp),name=rt.by_start[jp]['name'],kind=rt.by_start[jp]['kind'],eu_address=hx(eu),distinct_callers=len(callers),jp_alternatives=len(choices),eu_reverse_alternatives=len(reverse[eu]),independent_whole_range_anchor=hx(anchor) if anchor is not None else '',status=status))
    return rows,evidence,anchor_count

def run(rt,eu,out):
    rows,evidence,n=correlate(rt,read_eu(eu)); out=Path(out); out.mkdir(parents=True,exist_ok=False)
    for file,items,columns in [('callee_leads.csv',rows,['jp_address','name','kind','eu_address','distinct_callers','jp_alternatives','eu_reverse_alternatives','independent_whole_range_anchor','status']),('callsite_evidence.csv',evidence,['jp_caller','eu_caller','jp_callsite','eu_callsite','jp_callee','eu_callee'])]:
        with (out/file).open('w',newline='') as f:
            w=csv.DictWriter(f,fieldnames=columns); w.writeheader(); w.writerows(items)
    summary=dict(jp_sha256=SHA,eu_sha256=EU_SHA,layout_sha256=rt.layout_sha256,unique_whole_shape_caller_ranges=n,aligned_direct_calls=len(evidence),distinct_jp_callees=len({r['jp_address'] for r in rows}),candidate_pairs=len(rows),status_counts=dict(collections.Counter(r['status'] for r in rows)),unmatched_callee_leads_without_whole_range_anchor=sum(r['kind']=='asm' and r['status']=='multi_caller_lead' for r in rows),scope='Heuristic: unique whole-range shapes and aligned JAL targets, not authenticated EU function boundaries. Conflicts retained; no promotions.')
    write_json(out/'summary.json',summary); return summary

def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--baserom',required=True); p.add_argument('--layout',required=True); p.add_argument('--european',required=True); p.add_argument('--out',required=True); a=p.parse_args()
    try: print(json.dumps(run(Retail(a.baserom,a.layout),a.european,a.out),indent=2)); return 0
    except (ValueError,OSError,KeyError) as e: print(f'error: {e}',file=sys.stderr); return 2
if __name__=='__main__': raise SystemExit(main())
