#!/usr/bin/env python3
"""AOT lowering of the authenticated JP startup executable, separate from P69.
Reuse only the pure MIPS lowering functions from the original generator.
The startup executable is user supplied; no payload is redistributed.
"""
import ast,collections,hashlib,struct,sys
from pathlib import Path
root=Path(__file__).resolve().parents[1]
b=Path(sys.argv[1]).read_bytes()
assert hashlib.sha256(b).hexdigest()=='b909e1b1edf50800a5d0f7e117d85f44f34a2be6b45fc8aebec41e3d672fa6a6', 'wrong Japanese startup EXE'
base=0x801b0000; payload=b[2048:]; start,end=0x801b0d90,0x801c4f50
words={p:struct.unpack_from('<I',payload,p-base)[0] for p in range(start,end,4)}
# Reuse the same instruction/delay-slot lowering; no main-game options.
names={'isctl','fields','hx','r','signed','ins','block'}
module=ast.parse((root/'tools/generate.py').read_text()); funcs=[n for n in module.body if isinstance(n,ast.FunctionDef) and n.name in names]
ns={'words':words,'option_sites':{},'unsupported':collections.Counter(),'delay_unsupported':[]};exec(compile(ast.Module(body=funcs,type_ignores=[]),'bootstrap_lowering','exec'),ns)
leaders={start,0x801b3d98,0x801b4188,0x801b4198}
for a,w in words.items():
 o,s,t,d,sh,f,i=ns['fields'](w)
 if ns['isctl'](w):
  leaders.add(a+8)
  if o in (2,3):leaders.add(((a+4)&0xf0000000)|((w&0x3ffffff)<<2))
  elif o in (1,4,5,6,7):leaders.add(a+4+4*(i if i<32768 else i-65536))
for i in range(0,len(payload)-3,4):
 v=struct.unpack_from('<I',payload,i)[0]
 if v in words:leaders.add(v)
# Indirect BIOS stubs and exported function pointers are generally aligned.
# Include each likely entry following padding or JR; misses stop explicitly.
for a in words:
 if words.get(a-4)==0 and words[a]!=0:leaders.add(a)
leaders &= words.keys();ns['leaders']=leaders
out=Path(sys.argv[2]);out.parent.mkdir(parents=True,exist_ok=True)
groups=collections.defaultdict(list)
for a in sorted(leaders):groups[(a-start)//0x2000].append(a)
with out.open('w') as f:
 f.write('#include "runtime.h"\n#include <limits.h>\n#undef AT\n#define AT(a) do { h->at=(a); if(h->stopped || h->steps>=h->limit) { if(!h->stopped) stop(h,"instruction budget",h->at); return 1; } } while(0)\n')
 for g,aa in groups.items():
  f.write(f'static int boot_group_{g}(H*h){{switch(h->pc){{\n')
  for a in aa:f.write(f'case {ns["hx"](a)}:{{\n'+ns['block'](a).replace('return;', 'return 1;')+'}\n')
  f.write('default:return 0;}}\n')
 f.write(f'int boot_aot(H*h){{if(h->pc<{ns["hx"](start)})return 0;switch((h->pc-{ns["hx"](start)})>>13){{\n')
 for g in groups:f.write(f'case {g}:return boot_group_{g}(h);\n')
 f.write('default:return 0;}}\n')
print('Startup AOT:',len(words)*4,'bytes,',len(leaders),'block entries; unsupported static emissions:',dict(ns['unsupported']))
