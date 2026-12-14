#!/usr/bin/env python3
"""Fail when an exact runtime hook entry is added without updating its gate.
The stateful text-mode return may be any address and is separately guarded.
This is a source-maintenance check, not a replacement for gameplay tests.
"""
from pathlib import Path
import re
root=Path(__file__).resolve().parents[1]
rt=(root/'src/runtime.c').read_text()
# Extract C function bodies by balanced braces (these functions contain no
# braces inside string literals). Match only the PC equality sites.
def body(name):
    m=re.search(r'\b'+name+r'\(H\*h\)\s*\{',rt)
    assert m,name
    start=m.end();depth=1
    for i,ch in enumerate(rt[start:],start):
        depth+=(ch=='{')-(ch=='}')
        if not depth:return rt[start:i]
    raise AssertionError(name)
start=rt.index('if(runtime_hook_entry(h->pc)||text_mode_owner==h){')
end=rt.index('if(use_c&&',start)
chunks=[rt[start:end]]+[body(n) for n in ('pc_debug_dispatch','pc_vertical_ray','pc_full_noclip')]
for file in ('vertical_attacks.h','vertical_collision.h','inventory_cheats.h','vertical_autoaim.h','player_preferences.h','geometry_near_clip.h'):
    s=(root/'new'/file).read_text()
    if file=='inventory_cheats.h':s=s[s.index('static inline int pc_extra_cheat_hook('):]
    if file=='geometry_near_clip.h':s=s[s.index('static int pc_near_room_recover('):s.index('static void pc_near_flat_link(')]
    chunks.append(s)
expected=set(int(x,16) for x in re.findall(r'h->pc\s*(?:==|!=)\s*0x([0-9a-f]+)u','\n'.join(chunks)))
header=(root/'new/runtime_hook_route.h').read_text();base=int(re.search(r'pc-0x([0-9a-f]+)u',header)[1],16)
actual={base+128*int(i)+4*k for i,v in re.findall(r'\[(\d+)\]=0x([0-9a-f]+)u',header) for k in range(32) if int(v,16)&(1<<k)}
assert expected==actual,(sorted(expected-actual),sorted(actual-expected))
print(f'{len(actual)} exact hook addresses checked; dynamic text-mode owner remains separately routed')
