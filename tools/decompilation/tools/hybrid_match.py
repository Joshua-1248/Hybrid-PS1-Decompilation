#!/usr/bin/env python3
"""Hybrid JP matching-C workbench. Read-only retail analysis; never promotes C."""
import argparse
import collections
import concurrent.futures
import csv
import difflib
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

SHA = '968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401'
BASE, END = 0x80010000, 0x800DA800
EU_SHA = "1ed9da06062c19fdc9decfc1915542b428ae865125c273219c323eaea381188d"
REG = 'zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()

def digest(b): return hashlib.sha256(b).hexdigest()
def hx(n): return f'0x{n:08x}'
def integer(x): return int(x, 0)
def words(b):
    if len(b) % 4: raise ValueError('unaligned instruction bytes')
    return [w[0] for w in struct.iter_unpack('<I', b)]
def fields(w): return w >> 26, (w>>21)&31, (w>>16)&31, (w>>11)&31, (w>>6)&31, w&63, w&65535
def s16(n): return n if n < 32768 else n-65536

def target(pc, w):
    op, s, t, d, sh, f, i = fields(w)
    if op in (2, 3): return ((pc+4)&0xf0000000)|((w&0x3ffffff)<<2)
    if op in (4,5,6,7) or (op==1 and t in (0,1,16,17)): return (pc+4+4*s16(i))&0xffffffff
    return None

def is_call(w):
    op,s,t,d,sh,f,i = fields(w)
    return op==3 or (op==0 and f==9) or (op==1 and t in (16,17))

def mnemonic(w):
    op,s,t,d,sh,f,i=fields(w)
    if w==0: return 'nop'
    if op==0: return {0:'sll',2:'srl',3:'sra',4:'sllv',6:'srlv',7:'srav',8:'jr',9:'jalr',12:'syscall',13:'break',16:'mfhi',17:'mthi',18:'mflo',19:'mtlo',24:'mult',25:'multu',26:'div',27:'divu',32:'add',33:'addu',34:'sub',35:'subu',36:'and',37:'or',38:'xor',39:'nor',42:'slt',43:'sltu'}.get(f,f'special_{f:02x}')
    if op==1: return {0:'bltz',1:'bgez',16:'bltzal',17:'bgezal'}.get(t,f'regimm_{t:02x}')
    if op in (16,17,18,19):
        if s in (0,2,4,6): return {0:'mfc',2:'cfc',4:'mtc',6:'ctc'}[s]+str(op-16)
        return f'cop{op-16}'
    return {2:'j',3:'jal',4:'beq',5:'bne',6:'blez',7:'bgtz',8:'addi',9:'addiu',10:'slti',11:'sltiu',12:'andi',13:'ori',14:'xori',15:'lui',32:'lb',33:'lh',34:'lwl',35:'lw',36:'lbu',37:'lhu',38:'lwr',40:'sb',41:'sh',42:'swl',43:'sw',46:'swr',48:'lwc0',49:'lwc1',50:'lwc2',51:'lwc3',56:'swc0',57:'swc1',58:'swc2',59:'swc3'}.get(op,f'op_{op:02x}')

def disasm(pc,w):
    op,s,t,d,sh,f,i=fields(w); m=mnemonic(w); r=lambda n:'$'+REG[n]; dest=target(pc,w)
    if w==0: return 'nop'
    if op==0:
        if f in (0,2,3): a=f'{r(d)}, {r(t)}, {sh}'
        elif f in (4,6,7): a=f'{r(d)}, {r(t)}, {r(s)}'
        elif f==8: a=r(s)
        elif f==9: a=f'{r(d)}, {r(s)}'
        elif f in (16,18): a=r(d)
        elif f in (17,19): a=r(s)
        elif f in (24,25,26,27): a=f'{r(s)}, {r(t)}'
        elif f in (32,33,34,35,36,37,38,39,42,43): a=f'{r(d)}, {r(s)}, {r(t)}'
        else: a=f'0x{w:08x}'
    elif op in (2,3): a=hx(dest)
    elif op in (4,5): a=f'{r(s)}, {r(t)}, {hx(dest)}'
    elif dest is not None: a=f'{r(s)}, {hx(dest)}'
    elif op==15: a=f'{r(t)}, 0x{i:04x}'
    elif op in (8,9,10,11,12,13,14): a=f'{r(t)}, {r(s)}, {hex(i) if op>=12 else s16(i)}'
    elif op in (32,33,34,35,36,37,38,40,41,42,43,46): a=f'{r(t)}, {s16(i)}({r(s)})'
    elif op in (48,49,50,51,56,57,58,59): a=f'${t}, {s16(i)}({r(s)})'
    elif op in (16,17,18,19) and s in (0,2,4,6): a=f'{r(t)}, ${d}'
    else: a=f'0x{w:08x}'
    return f'{m} {a}'

class Retail:
    def __init__(self, baserom, layout):
        data=Path(baserom).read_bytes()
        if len(data)!=END-BASE+2048 or digest(data)!=SHA: raise ValueError('wrong Japanese 5.877 P69.EXE (SHA-256 mismatch)')
        self.payload=data[2048:]; self.layout_sha256=digest(Path(layout).read_bytes())
        self.rows=[]; self.code={}; self.by_start={}; self.by_name=collections.defaultdict(list); pos=BASE
        with Path(layout).open(newline='') as f:
            for row in csv.DictReader(f):
                a,b=int(row['start'],16),int(row['end'],16); k=row['kind']
                if a!=pos or b<=a or b>END or k not in ('c','asm','data','align','reserve'): raise ValueError(f'invalid layout at {row}')
                if k in ('c','asm') and (a%4 or b%4): raise ValueError('unaligned code range')
                r=dict(start=a,end=b,kind=k,name=row['name']); self.rows.append(r); self.by_start[a]=r; self.by_name[r['name']].append(r); pos=b
                if k in ('c','asm'):
                    for pc in range(a,b,4): self.code[pc]=a
        if pos!=END: raise ValueError('incomplete layout')
    def section(self,key):
        try: r=self.by_start.get(int(key,0))
        except ValueError:
            rs=self.by_name.get(key,[]); r=rs[0] if len(rs)==1 else None
        if not r or r['kind'] not in ('c','asm'): raise ValueError(f'not a unique code interval start/name: {key}')
        return r
    def bytes(self,r): return self.payload[r['start']-BASE:r['end']-BASE]
    def label(self,pc):
        a=self.code.get(pc); r=self.by_start.get(a)
        return (r['name']+(f'+0x{pc-a:x}' if pc!=a else '')) if r else hx(pc)
    def crossrefs(self):
        incoming=collections.defaultdict(list); outgoing=collections.defaultdict(list); ptrs=collections.defaultdict(list)
        for pc,a in self.code.items():
            w=struct.unpack_from('<I',self.payload,pc-BASE)[0]; dest=target(pc,w)
            if dest in self.code and self.code[dest]!=a:
                kind='direct_call' if is_call(w) else 'direct_transfer'; entry=(pc,dest,kind)
                incoming[self.code[dest]].append(entry); outgoing[a].append(entry)
        for r in self.rows:
            if r['kind']!='data': continue
            for pc in range((r['start']+3)&~3,r['end']-3,4):
                w=struct.unpack_from('<I',self.payload,pc-BASE)[0]
                if w in self.code: ptrs[self.code[w]].append((pc,w))
        return incoming,outgoing,ptrs

def shape_word(w):
    o=w>>26
    return w&0xfc000000 if o in (2,3) else w&0xffff0000 if o not in (0,1,4,5,6,7,16,17,18,19) else w

def features(ws):
    # Shape masks are deliberately lossy; they generate leads, not identity proofs.
    signature=[]; cop=0; calls=0; returns=0; branches=0; indirect=0
    for w in ws:
        o,s,t,d,sh,f,i=fields(w)
        if o in (16,17,18,19,48,49,50,51,56,57,58,59): cop+=1
        if is_call(w): calls+=1
        if o==0 and f==8 and s==31: returns+=1
        if o==0 and f in (8,9) and not (f==8 and s==31): indirect+=1
        if o in (1,4,5,6,7): branches+=1
        # Preserve opcode, SPECIAL funct and operand registers; ignore immediates
        # except branch offsets and shifts. Direct jumps omit absolute target.
        signature.append(shape_word(w))
    return dict(cop=cop,calls=calls,returns=returns,branches=branches,indirect=indirect,shape=digest(struct.pack('<'+'I'*len(signature),*signature)))

def write_json(path,obj):
    Path(path).parent.mkdir(parents=True,exist_ok=True); Path(path).write_text(json.dumps(obj,indent=2)+'\n')

def inventory(rt,out,staged_path=None):
    out=Path(out); out.mkdir(parents=True,exist_ok=True)
    staged={}
    if staged_path:
        with Path(staged_path).open(newline='') as f:
            for r in csv.DictReader(f):
                if r.get('staged_draft'): staged[int(r['start'],16)]=r['staged_draft']
    incoming,outgoing,ptrs=rt.crossrefs(); groups=collections.defaultdict(list); exact=collections.defaultdict(list); records=[]; kinds=collections.Counter(); counts=collections.Counter()
    for r in rt.rows:
        n=r['end']-r['start']; kinds[r['kind']]+=n; counts[r['kind']]+=1
        if r['kind'] not in ('asm','c'): continue
        b=rt.bytes(r); feat=features(words(b)); a=r['start']; name=r['name']
        flags=[]
        if feat['cop']: flags.append('coprocessor')
        if any(w>>26==15 and (w&65535)==0x1f80 for w in words(b)): flags.append('scratchpad_or_mmio_address')
        if any(w>>26 in (15,35) and (w>>16)&31==29 for w in words(b)): flags.append('explicit_stack_switch')
        if any(k=='direct_transfer' for _,_,k in outgoing[a]): flags.append('cross_interval_transfer')
        if any(w>>26==0 and w&63 in (12,13) for w in words(b)): flags.append('trap_or_syscall')
        if name.lower().startswith(('libapi_','libgte_','libgpu_','libetc_','libspu_','libcd_','highaddr_')): flags.append('library_or_highaddr_name')
        if feat['indirect']: flags.append('indirect_control')
        if not feat['returns']: flags.append('no_jr_ra')
        if any(p!=a for _,p,_ in incoming[a]) or any(p!=a for _,p in ptrs[a]): flags.append('possible_shared_entry')
        rec=dict(start=hx(a),end=hx(r['end']),kind=r['kind'],name=name,bytes=n,**feat,direct_incoming=len(incoming[a]),direct_outgoing=len(outgoing[a]),possible_data_pointers=len(ptrs[a]),staged_draft=staged.get(a,''),review_flags=';'.join(flags),sha256=digest(b))
        records.append(rec); groups[(n,feat['shape'])].append(rec); exact[(n,rec['sha256'])].append(rec)
    queue=[]
    for r in records:
        if r['kind']!='asm': continue
        peers=groups[(r['bytes'],r['shape'])]; identical=exact[(r['bytes'],r['sha256'])]
        r['asm_shape_peers']=';'.join(p['name'] for p in peers if p['kind']=='asm' and p['start']!=r['start'])
        r['matching_c_shape_peers']=';'.join(p['name'] for p in peers if p['kind']=='c')
        r['matching_c_exact_peers']=';'.join(p['name'] for p in identical if p['kind']=='c')
        # Ranking is only a review heuristic. Hardware and shared-entry rows are not discarded.
        r['priority']=round(1000/(1+r['bytes']/64)+min(r['direct_incoming'],20)*2+70*bool(r['matching_c_shape_peers'])+100*bool(r['matching_c_exact_peers'])+25*bool(r['staged_draft'])-25*bool(r['review_flags'])-12*r['calls'],2)
        queue.append(r)
        r['review_lane']='hardware_or_shared_review' if r['review_flags'] else 'conventional_candidate'
    queue.sort(key=lambda r:(r['review_lane']!='conventional_candidate',-r['priority'],r['start']))
    with (out/'queue.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=list(queue[0]) if queue else ['start']); writer.writeheader(); writer.writerows(queue)
    with (out/'shape_groups.csv').open('w',newline='') as f:
        writer=csv.writer(f); writer.writerow(['size','shape_sha256','asm_names','c_names','asm_count','c_count'])
        for (n,s),g in sorted(groups.items()):
            aa=[p['name'] for p in g if p['kind']=='asm']; cc=[p['name'] for p in g if p['kind']=='c']
            if aa and len(aa)+len(cc)>1: writer.writerow([n,s,';'.join(aa),';'.join(cc),len(aa),len(cc)])
    summary={'retail_sha256':SHA,'layout_sha256':rt.layout_sha256,'bytes':dict(kinds),'intervals':dict(counts),'matching_c_percent':100*kinds['c']/(kinds['c']+kinds['asm']),'unmatched_ranges':len(queue),'unmatched_bytes':sum(r['bytes'] for r in queue),'staged_ranges':sum(bool(r['staged_draft']) for r in queue),'staged_bytes':sum(r['bytes'] for r in queue if r['staged_draft']),'conventional_candidate_ranges':sum(r['review_lane']=='conventional_candidate' for r in queue),'asm_with_asm_shape_peer':sum(bool(r['asm_shape_peers']) for r in queue),'asm_with_c_shape_peer':sum(bool(r['matching_c_shape_peers']) for r in queue),'asm_with_c_exact_peer':sum(bool(r['matching_c_exact_peers']) for r in queue),'direct_cross_interval_transfers':sum(map(len,incoming.values())),'possible_data_code_pointers':sum(map(len,ptrs.values())),'scope':'Historical labels only; shape/pointer leads are heuristic, no promotion.'}
    write_json(out/'summary.json',summary); return summary

def inspect(rt,r):
    inc,out,ptr=rt.crossrefs(); a=r['start']; ws=words(rt.bytes(r)); lines=[]; delay=False
    for j,w in enumerate(ws):
        pc=a+4*j; dest=target(pc,w); text=disasm(pc,w)
        lines.append(f'{hx(pc)}  {w:08x}  {"[delay] " if delay else "        "}{text}'+(f'  ; {rt.label(dest)}' if dest is not None else ''))
        op,s,t,d,sh,f,i=fields(w); delay=dest is not None or (op==0 and f in (8,9))
    return {'target':{**r,'start':hx(a),'end':hx(r['end'])},'sha256':digest(rt.bytes(r)), 'features':features(ws),'incoming':[dict(site=hx(p),caller=rt.label(p),target=hx(d),kind=k) for p,d,k in inc[a]],'outgoing':[dict(site=hx(p),target=hx(d),callee=rt.label(d),kind=k) for p,d,k in out[a]],'possible_data_pointers':[dict(site=hx(p),target=hx(d)) for p,d in ptr[a]],'disassembly':lines,'scope':'Direct transfers and aligned literal pointers only; indirect calls, jump tables and LUI pairs not resolved. Unknown opcodes shown as raw words.'}

def crossbuild(rt, european, out):
    """Find aligned exact or full-shape JP ranges inside authenticated EU payload."""
    b=Path(european).read_bytes()
    if digest(b)!=EU_SHA or b[:8]!=b'PS-X EXE': raise ValueError('wrong EU retail P69.EXE (SHA-256 mismatch)')
    base,size=struct.unpack_from('<II',b,24)
    if base!=BASE or len(b)!=size+2048: raise ValueError('unexpected EU load range')
    eu=b[2048:]; ewords=words(eu); shape=[shape_word(w) for w in ewords]
    anchors=collections.defaultdict(list)
    for i in range(len(shape)-3): anchors[tuple(shape[i:i+4])].append(i)
    results=[]; summary=collections.Counter()
    for r in rt.rows:
        if r['kind']!='asm': continue
        expected=rt.bytes(r); jp=words(expected); norm=[shape_word(w) for w in jp]; exact=[]; shapes=[]
        off=eu.find(expected)
        while off!=-1:
            if off%4==0: exact.append(hx(base+off))
            off=eu.find(expected,off+1)
        # Rare 4-word anchor gives a complete search for the specified shape,
        # rather than a quadratic scan. No shape scan for short, ambiguous ranges.
        if len(norm)>=4:
            best=min(range(len(norm)-3),key=lambda i:len(anchors.get(tuple(norm[i:i+4]),())))
            for hit in anchors.get(tuple(norm[best:best+4]),()):
                start=hit-best
                if 0<=start<=len(shape)-len(norm) and shape[start:start+len(norm)]==norm:
                    addr=hx(base+start*4)
                    if addr not in exact: shapes.append(addr)
        status='unique_exact' if len(exact)==1 else 'multiple_exact' if exact else 'unique_shape' if len(shapes)==1 else 'multiple_shape' if shapes else 'no_full_range_match'
        summary[status]+=1
        results.append(dict(jp_start=hx(r['start']),name=r['name'],bytes=len(expected),status=status,exact_count=len(exact),shape_only_count=len(shapes),exact_eu_addresses=';'.join(exact),shape_only_eu_addresses=';'.join(shapes)))
    out=Path(out); out.mkdir(parents=True,exist_ok=True)
    with (out/'crossbuild.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=list(results[0])); writer.writeheader(); writer.writerows(results)
    result=dict(jp_sha256=SHA,eu_sha256=EU_SHA,ranges=len(results),status_counts=dict(summary),scope='Aligned whole-range exact or masked-shape matches in full EU payload, including data. No EU function boundaries or semantics established. Shape masks ignore many immediates; inspect before reuse.')
    write_json(out/'summary.json',result); return result

# ELF32 little-endian static linked MIPS function extractor. No pyelftools required.
def elf_function(path,symbol):
    b=Path(path).read_bytes()
    def read(fmt,off):
        if off<0 or off+struct.calcsize(fmt)>len(b): raise ValueError('truncated ELF')
        return struct.unpack_from(fmt,b,off)
    if len(b)<52 or b[:7]!=b'\x7fELF\x01\x01\x01': raise ValueError('expected ELF32 little-endian')
    et,em,ver,entry,phoff,shoff,flags,ehsize,phentsize,phnum,shentsize,shnum,shstrndx=read('<HHIIIIIHHHHHH',16)
    if (et,em,ver)!=(2,8,1) or shentsize!=40 or not shnum: raise ValueError('expected linked MIPS ET_EXEC with section headers')
    secs=[read('<10I',shoff+i*40) for i in range(shnum)]
    def section(i):
        if not 0<=i<len(secs): raise ValueError('bad ELF section index')
        s=secs[i]; off,size=s[4:6]
        if s[1]==8 or off+size>len(b): raise ValueError('bad file-backed ELF section')
        return s,b[off:off+size]
    if any(s[1] in (6,11) for s in secs): raise ValueError('dynamic ELF not supported')
    found=[]
    for i,s in enumerate(secs):
        if s[1]!=2: continue
        _,symtab=section(i); _,strings=section(s[6]); entsize=s[9]
        if entsize!=16 or len(symtab)%16: raise ValueError('invalid symtab')
        for off in range(0,len(symtab),16):
            stname,value,size,info,other,idx=struct.unpack_from('<IIIBBH',symtab,off)
            if stname>=len(strings): raise ValueError('bad symbol name')
            name=strings[stname:].split(b'\0',1)[0].decode('utf-8','replace')
            if name==symbol and info&15==2 and idx!=0: found.append((value,size,idx))
    if len(found)!=1: raise ValueError(f'expected one defined STT_FUNC symbol {symbol!r}, found {len(found)}')
    value,size,idx=found[0]; s,data=section(idx); off=value-s[3]
    if s[2]&6!=6 or size<=0 or value%4 or size%4 or off<0 or off+size>len(data): raise ValueError('function not fully contained in executable file-backed section')
    if phentsize!=32 or not phnum: raise ValueError('ELF has no program headers')
    segments=[read('<8I',phoff+i*phentsize) for i in range(phnum)]
    if not any(t==1 and fl&1 and v<=value and value+size<=v+filesz and value-v+poff==s[4]+off for t,poff,v,pa,filesz,memsz,fl,align in segments):
        raise ValueError('function not covered by an executable file-backed load segment')
    return value,data[off:off+size]

def compare(rt,r,elf,symbol):
    address,candidate=elf_function(elf,symbol); expected=rt.bytes(r); ew,cw=words(expected),words(candidate)
    # Exact byte comparison, no normalization, trimming or alignment tolerance.
    exact=address==r['start'] and candidate==expected
    mismatches=[]; pos_count=sum(a!=b for a,b in zip(ew,cw))+abs(len(ew)-len(cw))
    for i in range(max(len(ew),len(cw))):
        a=ew[i] if i<len(ew) else None; b=cw[i] if i<len(cw) else None
        if a==b: continue
        item={'offset':hx(i*4),'retail':None if a is None else f'{a:08x}','candidate':None if b is None else f'{b:08x}','retail_asm':None if a is None else disasm(r['start']+i*4,a),'candidate_asm':None if b is None else disasm(address+i*4,b)}
        if a is not None and b is not None: item['same_mnemonic']=mnemonic(a)==mnemonic(b)
        mismatches.append(item)
    alignment=[]
    for tag,i,j,k,l in difflib.SequenceMatcher(None,ew,cw,autojunk=False).get_opcodes():
        if tag!='equal': alignment.append(dict(operation=tag,retail_word_range=[i,j],candidate_word_range=[k,l]))
    return dict(target=r['name'],target_address=hx(r['start']),candidate_address=hx(address),address_correct=address==r['start'],expected_bytes=len(expected),candidate_bytes=len(candidate),expected_sha256=digest(expected),candidate_sha256=digest(candidate),exact_bytes_at_address=exact,positional_word_distance=pos_count,aligned_edit_word_count=sum(max(x['retail_word_range'][1]-x['retail_word_range'][0],x['candidate_word_range'][1]-x['candidate_word_range'][0]) for x in alignment),mismatches=mismatches,alignment=alignment,scope='Byte comparison only. Exact is evidence for this candidate, not historical toolchain proof or a promotion.')

def run_matrix(rt,r,source,symbol,config,out,jobs,timeout):
    config=Path(config); source=Path(source).resolve(); out=Path(out); out.mkdir(parents=True,exist_ok=True)
    conf=json.loads(config.read_text()); profiles=conf['profiles']; command=conf['command']
    if any(out.iterdir()): raise ValueError('matrix output directory must be empty (preserves previous results)')
    if not isinstance(command,list) or not command or not all(isinstance(x,str) for x in command): raise ValueError('command must be argv list')
    if not 1<=len(profiles)<=256 or not 1<=jobs<=16 or timeout<=0: raise ValueError('matrix limits exceeded')
    names=set()
    for p in profiles:
        if not re.fullmatch(r'[A-Za-z0-9_-]{1,80}',p['name']) or p['name'] in names or p['name']=='_repeats' or not isinstance(p['flags'],list) or not all(isinstance(x,str) for x in p['flags']): raise ValueError('invalid or duplicate profile')
        names.add(p['name'])
    def run(p,repeat=False):
        name=p['name']; d=(out/'_repeats'/name) if repeat else (out/name); d.mkdir(parents=True,exist_ok=False)
        elf=(d/'candidate.elf').resolve(); wd=d.resolve(); bindings=dict(source=str(source),elf=str(elf),symbol=symbol,address=hx(r['start']),workdir=str(wd),python=sys.executable,tool_dir=str(Path(__file__).resolve().parent),config_dir=str(config.resolve().parent))
        argv=[]
        for arg in command:
            if arg=='{flags}': argv.extend(p['flags'])
            else: argv.append(arg.format_map(bindings))
        result=dict(name=name,flags=p['flags'],argv=argv)
        try:
            with (d/'build.log').open('wb') as log:
                proc=subprocess.Popen(argv,cwd=wd,stdout=log,stderr=subprocess.STDOUT,start_new_session=True)
                try: proc.wait(timeout=timeout)
                except subprocess.TimeoutExpired:
                    import signal
                    try: os.killpg(proc.pid,signal.SIGKILL)
                    except ProcessLookupError: pass
                    proc.wait(); raise
            result['returncode']=proc.returncode
            if proc.returncode==0:
                cmp=compare(rt,r,elf,symbol); write_json(d/'diff.json',cmp)
                result.update({k:v for k,v in cmp.items() if k not in ('alignment','mismatches')}); result['status']='exact' if cmp['exact_bytes_at_address'] else 'different'
            else: result['status']='compile_or_link_failed'
        except (OSError,ValueError,subprocess.TimeoutExpired) as e:
            result.update(status='error',error=str(e))
        write_json(d/'result.json',result); return result
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool: results=list(pool.map(run,profiles))
    exact=[p for p in results if p['status']=='exact']; repeated=[]
    # Repeat every exact candidate from a fresh directory; compare output bytes, not just exit status.
    for e in exact:
        p=next(p for p in profiles if p['name']==e['name']); repeat=run(p,True); repeated.append(dict(name=e['name'],passed=repeat.get('status')=='exact' and repeat.get('candidate_sha256')==e['candidate_sha256']))
    distinct={x['candidate_sha256'] for x in results if 'candidate_sha256' in x}
    ranked=sorted(results,key=lambda x:(not x.get('exact_bytes_at_address',False),not x.get('address_correct',False),x.get('aligned_edit_word_count',10**9),x.get('positional_word_distance',10**9),x['name']))
    summary=dict(target=r['name'],source_sha256=digest(source.read_bytes()),config_sha256=digest(config.read_bytes()),retail_sha256=SHA,layout_sha256=rt.layout_sha256,profiles=len(results),status_counts=dict(collections.Counter(x['status'] for x in results)),distinct_compiled_byte_sequences=len(distinct),exact_repeats=repeated,ranked=ranked,scope='Candidate search only. No historical compiler authentication, no automatic promotion.')
    write_json(out/'summary.json',summary); return summary

def sweep_set(rt,r,sources,symbol,config,out,jobs,timeout):
    out=Path(out); out.mkdir(parents=True,exist_ok=True)
    if any(out.iterdir()): raise ValueError('sweep-set output directory must be empty')
    if not 1<=len(sources)<=64: raise ValueError('sweep-set supports 1 to 64 candidate source files')
    variants=[]; all_results=[]
    for i,source in enumerate(sources):
        source=Path(source).resolve(); d=out/f'variant_{i:03d}'
        result=run_matrix(rt,r,source,symbol,config,d,jobs,timeout)
        variants.append(dict(variant=d.name,source=str(source),source_sha256=result['source_sha256'],status_counts=result['status_counts'],exact_repeats=result['exact_repeats']))
        all_results.extend(dict(variant=d.name,**row) for row in result['ranked'])
    all_results.sort(key=lambda x:(not x.get('exact_bytes_at_address',False),not x.get('address_correct',False),x.get('aligned_edit_word_count',10**9),x.get('positional_word_distance',10**9),x['variant'],x['name']))
    groups=collections.defaultdict(list)
    for row in all_results:
        if 'candidate_sha256' in row: groups[row['candidate_sha256']].append(f"{row['variant']}/{row['name']}")
    summary=dict(target=r['name'],variants=variants,profiles=len(all_results),distinct_compiled_byte_sequences=len(groups),identical_output_groups=dict(groups),ranked=all_results,scope='Candidate-source and flag search only; no automatic promotion.')
    write_json(out/'summary.json',summary); return summary

def main():
    p=argparse.ArgumentParser(description=__doc__); p.add_argument('--baserom',type=Path,required=True); p.add_argument('--layout',type=Path,required=True); sub=p.add_subparsers(dest='command',required=True)
    q=sub.add_parser('queue'); q.add_argument('--out',required=True); q.add_argument('--staged-manifest')
    q=sub.add_parser('crossbuild'); q.add_argument('--european',required=True); q.add_argument('--out',required=True)
    q=sub.add_parser('inspect'); q.add_argument('target'); q.add_argument('--out',required=True)
    q=sub.add_parser('compare'); q.add_argument('target'); q.add_argument('--elf',required=True); q.add_argument('--symbol'); q.add_argument('--out',required=True)
    q=sub.add_parser('sweep'); q.add_argument('target'); q.add_argument('--source',required=True,action='append'); q.add_argument('--symbol'); q.add_argument('--matrix',required=True); q.add_argument('--out',required=True); q.add_argument('--jobs',type=int,default=2); q.add_argument('--timeout',type=int,default=60)
    a=p.parse_args()
    try:
        rt=Retail(a.baserom,a.layout)
        if a.command=='queue': result=inventory(rt,a.out,a.staged_manifest)
        elif a.command=='crossbuild': result=crossbuild(rt,a.european,a.out)
        else:
            r=rt.section(a.target)
            if a.command=='inspect': result=inspect(rt,r); write_json(a.out,result)
            elif a.command=='compare': result=compare(rt,r,a.elf,a.symbol or r['name']); write_json(a.out,result)
            else:
                result=run_matrix(rt,r,a.source[0],a.symbol or r['name'],a.matrix,a.out,a.jobs,a.timeout) if len(a.source)==1 else sweep_set(rt,r,a.source,a.symbol or r['name'],a.matrix,a.out,a.jobs,a.timeout)
        if a.command=='compare': print(json.dumps({k:v for k,v in result.items() if k not in ('mismatches','alignment')},indent=2)); return 0 if result['exact_bytes_at_address'] else 1
        if a.command=='sweep': print(json.dumps({k:v for k,v in result.items() if k!='ranked'},indent=2)); return 0 if any(x['passed'] for x in (result['exact_repeats'] if 'exact_repeats' in result else [v for group in result['variants'] for v in group['exact_repeats']])) else 1
        if a.command=='inspect': print(f"Wrote {a.out} ({len(result['disassembly'])} instruction words)")
        else: print(json.dumps(result,indent=2))
        return 0
    except (ValueError,OSError,KeyError,struct.error) as e:
        print(f'error: {e}',file=sys.stderr); return 2

if __name__=='__main__': raise SystemExit(main())
