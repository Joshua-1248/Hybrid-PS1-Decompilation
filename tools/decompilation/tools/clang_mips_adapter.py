#!/usr/bin/env python3
"""Modern MIPS-I diagnostic compiler adapter; NOT historical Sony cc1."""
import argparse
import os
from pathlib import Path
import re
import subprocess

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--source',required=True,type=Path); p.add_argument('--elf',required=True,type=Path); p.add_argument('--symbol',required=True); p.add_argument('--address',required=True,type=lambda x:int(x,0)); p.add_argument('flags',nargs=argparse.REMAINDER)
a=p.parse_args()
if not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*',a.symbol): p.error('invalid C symbol')
flags=a.flags[1:] if a.flags and a.flags[0]=='--' else a.flags
obj=a.elf.with_suffix('.o'); script=a.elf.with_suffix('.ld')
script.write_text(f'SECTIONS {{ .text 0x{a.address:08x} : SUBALIGN(4) {{ *(.text.{a.symbol}) *(.text .text.*) }} }}\n')
subprocess.run([os.environ.get('CLANG','clang'),'--target=mipsel-none-elf','-march=mips1','-mabi=32','-mno-abicalls','-fno-pic','-G0','-ffreestanding','-ffunction-sections',*flags,'-c',str(a.source),'-o',str(obj)],check=True)
subprocess.run([os.environ.get('LD_LLD','ld.lld'),'-m','elf32ltsmip','--entry='+a.symbol,'--no-undefined','-T',str(script),str(obj),'-o',str(a.elf)],check=True)
