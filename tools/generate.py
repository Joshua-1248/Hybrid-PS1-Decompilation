#!/usr/bin/env python3
"""Ahead-of-time direct C lowering. No runtime instruction decoder."""
import csv,struct,hashlib,sys,json,collections
from pathlib import Path
root=Path(__file__).resolve().parents[1]; out=root/'build/generated';out.mkdir(parents=True,exist_ok=True)
b=Path(sys.argv[1]).read_bytes(); assert hashlib.sha256(b).hexdigest()=='968f3ed561728c4212b44a3593fcf4d5331f9858a6a482e78ba8581bb5b32401','wrong retail image'
base=0x80010000; payload=b[2048:]; words={}; leaders=set(); sections=[]
for r in csv.DictReader(open(root/'reference/jp_layout.csv')):
 if r['kind'] not in ('asm','c'):continue
 a,e=int(r['start'],16),int(r['end'],16);assert (e-a)%4==0;leaders.add(a);sections.append((a,e,r['kind']))
 for p in range(a,e,4):words[p]=struct.unpack_from('<I',payload,p-base)[0]
def isctl(w):return w>>26 in (1,2,3,4,5,6,7) or (w>>26==0 and w&63 in (8,9))
def fields(w):return w>>26,(w>>21)&31,(w>>16)&31,(w>>11)&31,(w>>6)&31,w&63,w&65535
for a,w in words.items():
 o,s,t,d,sh,f,i=fields(w)
 if isctl(w):
  leaders.add(a+8)
  if o in (2,3):leaders.add(((a+4)&0xf0000000)|((w&0x3ffffff)<<2))
  elif o in (1,4,5,6,7):leaders.add(a+4+((i if i<32768 else i-65536)<<2))
for j in range(0,len(payload)-3,4):
 v=struct.unpack_from('<I',payload,j)[0]
 if v in words:leaders.add(v)
# Include any gap successor as its own block (already section starts).
leaders &= words.keys(); sorted_leaders=sorted(leaders); leaders=set(sorted_leaders)
unsupported=collections.Counter(); delay_unsupported=[]
def hx(a):return f'0x{a&0xffffffff:08x}u'
def r(n):return f'R({n})'
def signed(x):return f'(int32_t)({x})'
# Authenticated Japanese instruction sites; host-only alternatives, never patch guest RAM.
# EU code references and original words are recorded in reports/r16_cheat_mapping.md.
option_sites={0x800266f4:(0x24020001,'W(2,0);','PC_CANNOT_DIE'),
 0x80025c60:(0x2c42001d,'W(2,R(2)<10u);','PC_PANT10'),
 0x800379b8:(0x2842001e,'W(2,(int32_t)R(2)<13);','PC_PAIN13'),
 0x80026d38:(0xa0430009,'T();','PC_NO_RELOAD'),
 0x80026cc0:(0xa4620000,'T();','PC_NO_RELOAD'),
 0x80026990:(0xae03010c,'T();','PC_NO_LOOKAHEAD'),
 0x800269a8:(0xae02010c,'T();','PC_NO_LOOKAHEAD'),
 0x800269c4:(0xae02010c,'T();','PC_NO_LOOKAHEAD'),
 0x80026a04:(0xac206e7c,'T();','PC_NO_LOOKAHEAD'),
 0x80026a24:(0xac226e7c,'T();','PC_NO_LOOKAHEAD'),
 0x80026a40:(0xac226e7c,'T();','PC_NO_LOOKAHEAD')}
# EU turn-acceleration low-byte override (0xff), at the six corresponding
# JP parameter reads. Leave original configurable values untouched.
for a in (0x80025118,0x8002515c,0x80025340,0x80025370,0x80025518,0x8002555c):
 imm=0x6e14 if a in (0x80025118,0x8002515c) else 0x6e30
 option_sites[a]=(0x8c420000|imm,f'L(2,(readmem(h,R(2)+{hx(imm)},4)&0xffffff00u)|255u);','PC_NO_TURN_ACCEL')
# Moon jump: the same native configured jump mask used by the ground jump
# at 0x8002748c. While airborne and held, retain normal initial jump velocity
# (-0x680); release resumes native gravity. Existing ceiling clamp is untouched.
option_sites[0x80027368]=(0xa642004e,'writemem(h,R(18)+0x4eu,(R(19)&readmem(h,0x8009e948u,2))?0xf980u:R(2),2);T();','PC_MOON_JUMP')
# Paired FPS mode and interval overrides at original loads; do not overwrite saved retail settings.
for a,w in words.items():
 if w>>26==35 and (w&65535) in (0xe774,0xe944):
  # Restrict to individually identified game variable reads, not arbitrary matching displacements.
  if a in (0x80019384,0x800291c0,0x80033764,0x80033880,0x800344d0,0x80034954,0x80065984,0x80065bd0,0x80065fc8,0x8006c794):
   option_sites[a]=(w,f'L({(w>>16)&31},{int((w&65535)==0xe774)});','PC_FPS')
# Distinct target tracking / recenter branches. Preserve the target pointer and
# underlying tracking state; only bypass camera consumption of those values.
option_sites[0x800268bc]=(0x8f851934,'L(5,0);','(PC_NO_VERTICAL_AIM|PC_LOOK_ACTIVE_SENTINEL)')
option_sites[0x800269cc]=(0x8c426e78,'L(2,0);','(PC_NO_AUTO_CENTER|PC_LOOK_ACTIVE_SENTINEL)')
for a,(expected,_,_) in option_sites.items():
 assert words.get(a)==expected,(hex(a),hex(words.get(a,0)),hex(expected))
assert words[0x8006d668]==0x00052bc0 # Psy-Q VSync iteration timeout
def ins(a,w):
 o,s,t,d,sh,f,i=fields(w);x,y=r(s),r(t);si=i if i<32768 else i-65536;ad=f'({x}+{hx(si)})';z=None
 def W(n,v):return f'W({n},{v});'
 def L(n,v):return f'L({n},{v});'
 if o==0:
  if f in (0,2,3,4,6,7):
   amt=str(sh) if f<4 else f'({x}&31)';op='<<' if f in (0,4) else '>>';z=W(d,f'{signed(y) if f in (3,7) else y}{op}{amt}')
  elif f in (16,18):z=W(d,'h->hi' if f==16 else 'h->lo')
  elif f in (17,19):z=f'h->{"hi" if f==17 else "lo"}={x};T();'
  elif f in (24,25,26,27):z=f'md(h,{x},{y},{int(f in (24,26))},{int(f in (26,27))});'
  elif f in (32,33,34,35,36,37,38,39,42,43):
   exp={32:f'{x}+{y}',33:f'{x}+{y}',34:f'{x}-{y}',35:f'{x}-{y}',36:f'{x}&{y}',37:f'{x}|{y}',38:f'{x}^{y}',39:f'~({x}|{y})',42:f'{signed(x)}<{signed(y)}',43:f'{x}<{y}'}[f]
   if f in (32,34):z=f'{{int64_t v=(int64_t){signed(x)} {"+" if f==32 else "-"} {signed(y)};if(v>INT32_MAX||v<INT32_MIN)stop(h,"arithmetic overflow",{hx(a)});W({d},v);}}'
   else:z=W(d,exp)
 elif o in (8,9,10,11,12,13,14,15):
  exp={8:f'{x}+{hx(si)}',9:f'{x}+{hx(si)}',10:f'{signed(x)}<{si}',11:f'{x}<{hx(si)}',12:f'{x}&{hx(i)}',13:f'{x}|{hx(i)}',14:f'{x}^{hx(i)}',15:hx(i<<16)}[o]
  if o==8:z=f'{{int64_t v=(int64_t){signed(x)}+({si});if(v>INT32_MAX||v<INT32_MIN)stop(h,"arithmetic overflow",{hx(a)});W({t},v);}}'
  else:z=W(t,exp)
 elif o in (32,33,35,36,37):
  n={32:1,33:2,35:4,36:1,37:2}[o];exp=f'readmem(h,{ad},{n})';exp=('(int8_t)' if o==32 else '(int16_t)' if o==33 else '')+exp;z=L(t,exp)
 elif o in (40,41,43):z=f'writemem(h,{ad},{y},{ {40:1,41:2,43:4}[o]});T();'
 elif o in (34,38):z=L(t,f'merge_load(h,{ad},{y},{t},{int(o==34)})')
 elif o in (42,46):z=f'merge_store(h,{ad},{y},{int(o==42)});T();'
 elif o==16 and d==12 and s in (0,4):
  z=L(t,'h->cop0_status') if s==0 else f'h->cop0_status={y};h->irq_enabled={y}&1;T();'
 elif o==18 and s in (0,2,4,6):
  z=L(t,f'gte_read(h,{d},{int(s==2)})') if s in (0,2) else f'gte_write(h,{d},{int(s==6)},{y});T();'
 elif o==50:z=f'gte_write(h,{t},0,readmem(h,{ad},4));T();'
 elif o==58:
  z=f'pc_store_sxy(h,{ad},{t});T();' if t in (12,13,14,15) else f'writemem(h,{ad},gte_read(h,{t},0),4);T();' 
 elif o==18 and s>=16:z=f'gte_cmd(h,{hx(w&0x1ffffff)});T();'
 if z is None:
  key='GTE' if o in (18,50,58) else 'COP0' if o==16 else 'trap' if o==0 and f in (12,13) else f'op_{o}_{f}'
  unsupported[key]+=1;z=f'stop(h,"unsupported {key}",{hx(w)});return;'
 if a in option_sites:
  _,alt,flag=option_sites[a]
  condition=f'(pc_options & {flag})'
  if 'PC_LOOK_ACTIVE_SENTINEL' in flag:
   condition=f'(pc_options & {flag.replace("|PC_LOOK_ACTIVE_SENTINEL", "")}) || pc_manual_pitch(h)'
  z=f'if({condition}){{{alt}}}else{{{z}}}'
 # Native manual pad look: original comparison and delay-slot constant.
 # Limit depends on effective True 3D + Full Vertical Look; retain every tick.
 pitch_sites={0x80026a84:(0x2842feac,'W(2,(int32_t)R(2)<-pc_pitch_limit());'),
              0x80026a8c:(0x2402feac,'W(2,-pc_pitch_limit());'),
              0x80026ac0:(0x28420155,'W(2,(int32_t)R(2)<=pc_pitch_limit());'),
              0x80026ac8:(0x24020154,'W(2,pc_pitch_limit());')}
 if a in pitch_sites:
  expected,z=pitch_sites[a];assert w==expected,(hex(a),hex(w))
 if a==0x8006d668:
  z='W(5,clock_frame_budget(h,(uint32_t)(R(5)<<15)));'
 return f'AT({hx(a)});{z}\n'
def block(a):
 lines=[];p=a
 while p in words:
  w=words[p];o,s,t,d,sh,f,i=fields(w);x,y=r(s),r(t);si=i if i<32768 else i-65536
  if isctl(w):
   if o in (2,3):dest=hx(((p+4)&0xf0000000)|((w&0x3ffffff)<<2));link=31 if o==3 else 0
   elif o==0:dest=x;link=d if f==9 else 0
   else:
    cond={1:f'{signed(x)}{"<" if t==0 else ">="}0',4:f'{x}=={y}',5:f'{x}!={y}',6:f'{signed(x)}<=0',7:f'{signed(x)}>0'}[o];dest=f'({cond})?{hx(p+4+4*si)}:{hx(p+8)}';link=0
   lines.append(f'AT({hx(p)});{{uint32_t dest={dest};W({link},{hx(p+8)});\n')
   if p+4 not in words or isctl(words[p+4]):
    delay_unsupported.append(p);lines.append(f'stop(h,"unsupported control in delay slot",{hx(p+4)});return;}}\n')
   else:lines.append(ins(p+4,words[p+4]));lines.append('if(!h->stopped) h->pc=dest;return;}\n')
   return ''.join(lines)
  lines.append(ins(p,w));p+=4
  if p in leaders:break
 lines.append(f'h->pc={hx(p)};return;\n');return ''.join(lines)
groups=collections.defaultdict(list)
for a in sorted_leaders:groups[(a-base)//0x2000].append(a)
for g,aa in groups.items():
 with open(out/f'block_{g:03d}.c','w') as f:
  f.write('#include "runtime.h"\n#include <limits.h>\n')
  if any((a-base)//0x2000==g for a in option_sites):f.write('#include "pc_options.h"\n')
  f.write(f'void group_{g}(H*h){{switch(h->pc){{\n')
  for a in aa:f.write(f'case {hx(a)}:{{\n'+block(a)+'}\n')
  f.write('default:stop(h,"unknown block entry",h->pc);return;}}\n')
with open(out/'dispatch.c','w') as f:
 f.write('#include "runtime.h"\n');f.writelines(f'void group_{g}(H*);\n' for g in groups)
 f.write('int aot_dispatch(H*h){if(h->pc<LOAD_BASE)return 0;switch((h->pc-LOAD_BASE)>>13){\n');f.writelines(f'case {g}:group_{g}(h);return 1;\n' for g in groups);f.write('default:return 0;}}\n')
# Write guard for the immutable AOT instruction ranges. Adjacent intervals are merged.
ranges=[]
for a,e,k in sections:
 if ranges and ranges[-1][1]==a:ranges[-1]=(ranges[-1][0],e)
 else:ranges.append((a,e))
with open(out/'code_ranges.c','w') as f:
 f.write('#include "runtime.h"\nstatic const uint32_t ranges[][2]={\n')
 for a,e in ranges:f.write('{'+hx(a-0x80000000)+','+hx(e-0x80000000)+'},\n')
 f.write('};\nint code_overlap(uint32_t p,unsigned n){size_t lo=0,hi=sizeof ranges/sizeof ranges[0];if(p>=ranges[hi-1][1]||p+n<=ranges[0][0])return 0;if(p<ranges[0][1])return 1;while(lo<hi){size_t m=lo+(hi-lo)/2;if(ranges[m][1]<=p)lo=m+1;else hi=m;}return lo<sizeof ranges/sizeof ranges[0]&&p+n>ranges[lo][0];}\n')
report={'sections' :len(sections),'code_bytes':len(words)*4,'matching_source_bytes':sum(e-a for a,e,k in sections if k=='c'),'block_entries':len(leaders),'translation_units':len(groups),'immutable_code_ranges':len(ranges),'unsupported_instruction_emissions':dict(unsupported),'unsupported_delay_sites':[hex(x) for x in delay_unsupported]}
(root/'reports/generation.json').write_text(json.dumps(report,indent=2)+'\n');print(report)
