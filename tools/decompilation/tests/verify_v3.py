#!/usr/bin/env python3
"""Synthetic invariants plus independently checked authenticated retail reports."""
import argparse, collections, csv, json, sys, tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from hybrid_match import Retail, words, write_json, BASE
import hybrid_flow as flow
import hybrid_switch as sw

def I(o,s,t,i): return (o<<26)|(s<<21)|(t<<16)|(i&65535)
def R(s,t,d,f,sh=0): return (s<<21)|(t<<16)|(d<<11)|(sh<<6)|f
JR=0x03e00008

def main():
    p=argparse.ArgumentParser(); p.add_argument('--baserom',required=True); p.add_argument('--layout',required=True); p.add_argument('--out',required=True); a=p.parse_args(); rt=Retail(a.baserom,a.layout); tests=[]
    def check(n,c):
        assert c,n; tests.append(n)
    def analyze(ws,switches=None): return flow.inspect(ws,BASE,switches)
    def at(ws,pc):
        g=flow.Graph(ws,BASE); states,*_=flow.analyze(g); return states[(BASE+4*pc,None)]
    def access(ws,i):
        _,d=analyze(ws); return next(a for a in d['accesses'] if int(a['pc'],16)==BASE+4*i)
    # Conditional branches and slots, join of agreeing/disagreeing origins.
    s,d=analyze([I(4,4,0,2),I(9,4,8,16),0,I(35,8,2,8),JR,0]); check('branch delay slot flows to both successors',access([I(4,4,0,2),I(9,4,8,16),0,I(35,8,2,8),JR,0],3)['offset']==24)
    check('branch outcomes represented',{'taken','not_taken'}<={e['kind'] for e in d['edges']})
    w=[I(4,4,0,2),I(9,4,8,16),I(9,5,8,16),I(35,8,2,8),JR,0]; check('conflicting join drops origin',access(w,3)['origin']=='unknown')
    w=[I(4,0,0,2),0,I(9,0,2,999),JR,I(9,0,2,7)]; s,d=analyze(w); check('unconditional branch skips dead word',s['unreached_instruction_addresses']==1); check('return delay slot contributes return value',d['returns'][0]['v0_after_slot']==('absolute',7))
    w=[I(4,4,0,0),I(9,4,8,4),JR,0]; s,d=analyze(w); check('shared normal and slot entry distinguished',s['shared_delay_slot_addresses']==1)
    s,d=analyze([I(4,0,0,-1),0]); check('loop SCC',s['cyclic_components']==1)
    s,d=analyze([I(4,4,0,-1),I(9,4,4,1),JR,0]); check('changing loop induction origin converges',s['analysis_iterations']<20)
    s,d=analyze([JR]); check('missing delay slot flagged','missing_delay_slot' in s['flags'])
    s,d=analyze([JR,JR,0]); check('branch in slot explicitly unresolved','control_in_delay_slot' in s['flags'])
    s,d=analyze([R(8,0,0,8),0,JR,0]); check('indirect jump not guessed',s['indirect_jumps']==1 and s['unreached_instruction_addresses']==2)
    s,d=analyze([I(4,0,0,32),0]); check('outside jump recorded','cross_range_exit' in s['flags'])
    s,d=analyze([12,JR,0]); check('trap ends normal CFG','trap_exit' in s['flags'] and s['unreached_instruction_addresses']==2)
    # Cross-block memory, signed offsets, old load value and spill recovery.
    w=[I(9,4,8,16),I(35,8,8,4),I(35,8,2,8),I(35,8,3,12),JR,0]; check('load delay old pointer visible',access(w,2)['offset']==24); check('loaded unknown pointer after delay',access(w,3)['origin']=='unknown')
    w=[I(35,4,8,0),I(9,5,8,8),I(35,8,2,12),JR,0]; check('following normal write overrides delayed load',access(w,2)['origin']=='arg1' and access(w,2)['offset']==20)
    w=[I(9,29,29,-32),I(43,29,4,8),I(9,0,4,0),I(35,29,4,8),0,I(35,4,2,12),JR,I(9,29,29,32)]; s,d=analyze(w); check('stack frame offset recovered',s['minimum_observed_sp_offset']==-32); check('spill reload preserves argument origin',access(w,5)['origin']=='arg0'); check('stack restored in return delay slot',s['sp_restored_return_sites']==1)
    w[2]=I(40,29,0,9); check('partial store kills overlapping word spill',access(w,5)['origin']=='unknown')
    w[2]=I(43,5,0,0); check('unknown alias store drops stack evidence',access(w,5)['origin']=='unknown')
    w=[I(15,0,8,0x800a),I(9,8,8,-16),I(43,8,4,4),JR,0]; check('signed global offset',access(w,2)['offset']==0x8009fff4)
    w=[R(4,0,16,33),R(4,0,8,33),(3<<26)|((0x80030000>>2)&0x3ffffff),0,I(35,16,2,8),I(35,8,3,8),JR,0]; check('call summary preserves saved register',access(w,4)['origin']=='arg0'); check('call summary drops caller-saved register',access(w,5)['origin']=='unknown'); check('callsite register origins recorded before ABI clobber',analyze(w)[1]['calls'][0]['a0_origin']==('arg0',0))
    w=[I(9,0,2,12),JR,I(35,4,2,0)]; s,d=analyze(w); check('return load delay not treated as immediate',d['returns'][0]['v0_after_slot']==('absolute',12) and d['returns'][0]['pending_commit_differs'])
    w=[I(9,4,8,16),0xffffffff,I(35,8,2,4),JR,0]; check('unsupported instruction discards origins',access(w,2)['origin']=='unknown')
    # Switch fixture, exact shape and strict rejection cases.
    table=0x80020000; entries=[BASE+40,BASE+44,BASE+40]; tables={table:dict(name='test_switch',entries=entries)}; code=set(entries)
    w=[I(11,4,2,3),I(4,2,0,9),0,R(0,4,3,0,2),I(15,0,1,0x8002),R(1,3,1,33),I(35,1,2,0),0,R(2,0,0,8),0,JR,0,JR,0]; hit=sw.find_dispatches(w,BASE,tables,code); check('strict guarded table pattern',len(hit)==1 and hit[BASE+32]['targets']==sorted(set(entries)))
    s,d=analyze(w,hit); check('candidate switch edges retained with unresolved exit',s['switch_candidate_edges']==2 and s['indirect_jumps']==1)
    for name,idx,val in [('guard count exceeds table',0,I(11,4,2,4)),('guard slot overwrites index',2,I(9,4,4,1)),('wrong index shift',3,R(0,4,3,0,1)),('load delay not nop',7,I(9,0,2,1)),('wrong jump register',8,R(3,0,0,8))]:
        v=w.copy(); v[idx]=val; check(name,not sw.find_dispatches(v,BASE,tables,code))
    check('invalid table pointer rejected',not sw.find_dispatches(w,BASE,tables,{BASE+40}))
    check('unlabeled table rejected',not sw.find_dispatches(w,BASE,{},code))
    # Real retail, exact decoded table words and report consistency.
    with tempfile.TemporaryDirectory() as td:
        root=Path(td); base=flow.scan(rt,root/'base'); expanded=flow.scan(rt,root/'expanded',expand_switches=True); tables_report=sw.scan(rt,root/'tables')
        check('all 256 unmatched ranges analyzed',base['ranges']==expanded['ranges']==256)
        check('instruction coverage totals exact layout bytes',(base['reachable_instruction_addresses']+base['unreached_instruction_addresses'])*4==sum(r['end']-r['start'] for r in rt.rows if r['kind']=='asm'))
        check('switch expansion improves coverage without pretending indirect exits are solved',expanded['reachable_instruction_addresses']>base['reachable_instruction_addresses'] and expanded['indirect_jumps']>=base['indirect_jumps'])
        check('all named table entries independently checked',all(int.from_bytes(rt.payload[p-BASE:p-BASE+4],'little') in rt.code for r in sw.named_tables(rt).values() for p in range(r['start'],r['end'],4)))
        for d in json.loads((root/'tables'/'dispatches.json').read_text()):
            table=int(d['table'],16); ptrs=[int.from_bytes(rt.payload[table-BASE+i*4:table-BASE+i*4+4],'little') for i in range(d['count'])]; assert list(map(lambda x:int(x,16),d['entries']))==ptrs
        check('all guarded dispatch table entries re-decoded',tables_report['guarded_dispatch_leads']>0)
        rows=list(csv.DictReader((root/'base'/'flow_memory.csv').open())); check('memory record count matches summary',len(rows)==base['memory_access_contexts']); check('callsite evidence count matches graph',len(list(csv.DictReader((root/'base'/'callsite_arguments.csv').open())))==base['call_sites'])
        check('entry-rooted argument access counts match',sum(r['origin'].startswith('arg') for r in rows)==base['argument_relative_accesses'])
        flow.scan(rt,root/'example','ecd_update_by_type',True); check('target CFG JSON and graph emitted',(root/'example'/'flow.dot').exists() and json.loads((root/'example'/'flow.json').read_text())['summary']['switch_candidate_edges']>0)
        wrong=root/'wrong'; wrong.write_bytes(b'bad')
        try: Retail(wrong,a.layout); rejected=False
        except ValueError: rejected=True
        check('wrong retail hash rejected',rejected)
    write_json(a.out,dict(passed=len(tests),tests=tests,baseline=base,expanded=expanded,switches=tables_report,scope='Synthetic instruction/dataflow invariants and retail static reports; not dynamic emulator validation or matching C.')); print(f'{len(tests)} checks passed')
if __name__=='__main__': main()
