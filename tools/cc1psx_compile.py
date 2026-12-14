#!/usr/bin/env python3
import argparse, os, subprocess, tempfile, pathlib, sys

def run(cmd, **kw):
    subprocess.run(cmd, check=True, **kw)

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--cc1', required=True)
    ap.add_argument('--qemu', default='')
    ap.add_argument('--clang', default='clang')
    ap.add_argument('--objcopy', default='llvm-objcopy')
    ap.add_argument('--include', action='append', default=[])
    ap.add_argument('--section', required=True)
    ap.add_argument('--symbol', default='')
    ap.add_argument('--preserve-relocs', action='store_true')
    ap.add_argument('--aspsx-indexed-symbols', action='store_true')
    ap.add_argument('--layout', default='config/jp_layout.csv')
    ap.add_argument('-o','--output', required=True)
    ap.add_argument('source')
    args=ap.parse_args()
    with tempfile.TemporaryDirectory() as td:
        td=pathlib.Path(td)
        pp=td/'in.i'; asm=td/'out.s'; fixed=td/'out.fixed.s'; obj=td/'out.o'
        cpp=[args.clang,'-E','-P','-nostdinc']
        for inc in args.include: cpp += ['-I',inc]
        cpp += [args.source,'-o',str(pp)]
        run(cpp)
        cmd=[]
        if args.qemu: cmd.append(args.qemu)
        cmd += [args.cc1,'-quiet','-O2','-G0','-mips1','-mcpu=3000','-msoft-float',str(pp),'-o',str(asm)]
        run(cmd)
        out=[]
        import re
        indexed_symbol_re = re.compile(r'^\s*(lb|lbu|lh|lhu|lw|sb|sh|sw)\s+(\$[^,]+),([A-Za-z_.$][\w.$]*)\((\$[^)]+)\)\s*$')
        for line in asm.read_text().splitlines():
            stripped=line.strip()
            if stripped == '#nop':
                out.append('\tnop')
            elif stripped.startswith('move\t') or stripped.startswith('move '):
                operands=stripped.split(None,1)[1]
                dst,src=[x.strip() for x in operands.split(',',1)]
                out.append(f'\taddu\t{dst},{src},$zero')
            elif args.aspsx_indexed_symbols:
                m=indexed_symbol_re.match(line)
                if m:
                    op, reg, symbol, base = m.groups()
                    # Sony ASPSX expands symbolic indexed memory operands through
                    # $at. LLVM's assembler instead reuses the destination register
                    # for loads, which changes otherwise matching retail bytes.
                    out.append(f'\tlui\t$1,%hi({symbol})')
                    out.append(f'\taddu\t$1,$1,{base}')
                    out.append(f'\t{op}\t{reg},%lo({symbol})($1)')
                else:
                    out.append(line)
            else:
                out.append(line)
        fixed.write_text('\n'.join(out)+'\n')
        run([args.clang,'--target=mipsel-none-elf','-c',str(fixed),'-o',str(obj)])
        # Old GAS-compatible assemblers may pad a standalone .text section to its
        # alignment after .end. Fixed-address retail layout must contain only the
        # function bytes. These Pass31 leaves have no internal relocations, so
        # extract the compiled .text bytes, require any tail to be zero padding,
        # trim to the catalogued retail span, then wrap those bytes in a named
        # section with the original global function symbol.
        import csv
        expected=None
        with open(args.layout, newline='') as f:
            for row in csv.DictReader(f):
                if row['name'] == args.section:
                    expected=int(row['end'],0)-int(row['start'],0); break
        if expected is None:
            raise SystemExit(f'layout section not found: {args.section}')
        raw=td/'text.bin'
        run([args.objcopy,'-O','binary','--only-section=.text',str(obj),str(raw)])
        data=raw.read_bytes()
        if len(data) < expected:
            raise SystemExit(f'{args.section}: compiler emitted {len(data)} bytes, expected {expected}')
        if any(data[expected:]):
            raise SystemExit(f'{args.section}: nonzero bytes beyond expected retail span')
        pathlib.Path(args.output).parent.mkdir(parents=True,exist_ok=True)
        if args.preserve_relocs:
            renamed=td/'renamed.o'
            run([args.objcopy,'--rename-section',f'.text=.text.{args.section},alloc,load,readonly,code',str(obj),str(renamed)])
            run([args.objcopy,'--set-section-alignment',f'.text.{args.section}=4',str(renamed),args.output])
        else:
            raw.write_bytes(data[:expected])
            import re
            symbol=args.symbol
            if not symbol:
                m=re.search(r'^\s*\.globl\s+([^\s]+)', asm.read_text(), re.M)
                symbol=m.group(1) if m else args.section
            wrap=td/'wrap.s'
            raw_path=str(raw).replace('\\','/')
            wrap.write_text(f'.set noreorder\n.set noat\n.section .text.{args.section},"ax",@progbits\n.balign 4\n.globl {symbol}\n{symbol}:\n.incbin "{raw_path}"\n.size {symbol}, .-{symbol}\n')
            run([args.clang,'--target=mipsel-none-elf','-c',str(wrap),'-o',args.output])
if __name__=='__main__': main()
