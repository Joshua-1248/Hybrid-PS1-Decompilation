#!/usr/bin/env python3
"""Restricted Unicorn runner for the authenticated static i386 PSX cc1 only.
Only one explicit input and output file; no guest network, processes or general filesystem.
Experimental Linux ABI subset. Unknown syscalls fail closed.
"""
import hashlib, os, struct, sys, pathlib, errno, re
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_INTR, UC_HOOK_MEM_INVALID, UcError
from unicorn.x86_const import *
SHA='0359379289db8e3904b8ed3b25b422ca631c8d71ab2f543d533c39ed2967764f'
P=4096
up=lambda x:(x+P-1)&-P
pack=lambda *x:struct.pack('<'+'I'*len(x),*x)

def main(argv):
    if len(argv)<4: raise ValueError('usage: runner cc1 [flags] input.i -o output.s')
    exe=pathlib.Path(argv[0]).read_bytes()
    if hashlib.sha256(exe).hexdigest()!=SHA: raise ValueError('wrong compiler hash')
    if argv.count('-o')!=1 or argv[-2]!='-o': raise ValueError('explicit -o required')
    infile=pathlib.Path(argv[-3]).resolve(strict=True); outfile=pathlib.Path(argv[-1]).resolve()
    if infile==outfile or not infile.is_file() or outfile.exists() or infile.stat().st_size>16*1024*1024: raise ValueError('input/output conflict')
    if any(not a.startswith('-') for a in argv[1:-3]): raise ValueError('only simple compiler flags supported')
    args=['cc1',*argv[1:-3],'/input.i','-o','/output.s']
    u=Uc(UC_ARCH_X86,UC_MODE_32)
    eh=struct.unpack_from('<16sHHIIIIIHHHHHH',exe); entry=eh[4]; phoff=eh[5]; phsize=eh[9]; phnum=eh[10]
    segs=[struct.unpack_from('<8I',exe,phoff+i*phsize) for i in range(phnum)]
    load=[s for s in segs if s[0]==1]; lo=min(s[2]&-P for s in load); hi=max(up(s[2]+s[5]) for s in load)
    u.mem_map(lo,hi-lo)
    for t,off,va,pa,fs,ms,fl,al in load: u.mem_write(va,exe[off:off+fs])
    stack=0xb0000000; top=stack+16*1024*1024; u.mem_map(stack,top-stack)
    gdt=0x10000; u.mem_map(gdt,P); u.reg_write(UC_X86_REG_GDTR,(0,gdt,P-1,0))
    # Flat user segments; TLS descriptor added by set_thread_area.
    def desc(base,limit,access,flags): return struct.pack('<HHBBBB',limit&65535,base&65535,(base>>16)&255,access,((limit>>16)&15)|(flags<<4),(base>>24)&255)
    u.mem_write(gdt+8,desc(0,0xfffff,0x9a,0xc)); u.mem_write(gdt+16,desc(0,0xfffff,0x92,0xc))
    # Initialize flat 32-bit segments; install TLS selector when requested.
    for reg in (UC_X86_REG_DS,UC_X86_REG_ES,UC_X86_REG_SS): u.reg_write(reg,16)
    u.reg_write(UC_X86_REG_CS,8)
    sp=top-64
    def pushstr(b):
        nonlocal sp
        sp-=len(b); u.mem_write(sp,b); return sp
    ap=[pushstr(x.encode()+b'\0') for x in args]; ep=[pushstr(b'LANG=C\0'),pushstr(b'LC_ALL=C\0')]; rand=pushstr(bytes(range(16))); plat=pushstr(b'i686\0')
    aux=[3,lo+phoff,4,phsize,5,phnum,6,P,7,0,8,0,9,entry,11,1000,12,1000,13,1000,14,1000,15,plat,16,0,17,100,23,0,25,rand,31,ap[0],0,0]
    words=[len(ap),*ap,0,*ep,0,*aux]; sp=(sp-4*len(words))&~15; u.mem_write(sp,pack(*words)); u.reg_write(UC_X86_REG_ESP,sp)
    brk=hi; brkmap=hi; nxt=0x40000000; fds={}; temps={}; nextfd=3; output=bytearray(); exitcode=None; trace=[]; failure=None
    def cstr(p):
        b=bytearray()
        for i in range(4096):
            c=u.mem_read(p+i,1)[0]
            if not c: return b.decode('ascii','strict')
            b.append(c)
        raise ValueError('long pathname')
    def ret(x): u.reg_write(UC_X86_REG_EAX,x&0xffffffff)
    def syscall(uc,num,user):
        nonlocal brk,brkmap,nxt,nextfd,exitcode,failure
        if num!=0x80: failure=f'interrupt {num}'; uc.emu_stop(); return
        n=uc.reg_read(UC_X86_REG_EAX); a,b,c,d,e,f=[uc.reg_read(r) for r in (UC_X86_REG_EBX,UC_X86_REG_ECX,UC_X86_REG_EDX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)]
        trace.append(n)
        try:
            if n in (1,252): exitcode=a; uc.emu_stop(); return
            if n==45:
                if a==0: ret(brk); return
                if a<hi or a>hi+256*1024*1024: ret(brk); return
                if up(a)>brkmap: uc.mem_map(brkmap,up(a)-brkmap); brkmap=up(a)
                brk=a; ret(brk); return
            if n==243:
                idx,base,lim,flags=struct.unpack('<4I',uc.mem_read(a,16)); idx=6 if idx==0xffffffff else idx
                if idx!=6: raise ValueError('unsupported TLS descriptor')
                uc.mem_write(gdt+idx*8,desc(base,lim,0xf2,0xc)); uc.mem_write(a,pack(idx)); ret(0); return
            if n in (258,311): ret(1234 if n==258 else 0); return
            if n in (384,386,422,435): ret(-errno.ENOSYS); return
            if n in (125,91,174,175,186): ret(0); return # private memory / single-thread signal bookkeeping
            if n in (192,90):
                if n==90: a,b,c,d,e,f=struct.unpack('<6I',uc.mem_read(a,24))
                if e!=0xffffffff or a!=0 or not 0<b<=128*1024*1024 or nxt+up(b)>0x60000000: ret(-errno.ENOMEM); return
                sz=up(b); addr=nxt; nxt+=sz+P; uc.mem_map(addr,sz); ret(addr); return
            if n in (5,295):
                name=cstr(a if n==5 else b); flags=b if n==5 else c
                if name=='/input.i' and (flags&3)==0: data=infile.read_bytes(); mode='r'
                elif name=='/output.s' and (flags&3) in (1,2): data=output; mode='w'
                elif re.fullmatch(r'/tmp/ct[A-Za-z0-9]+',name):
                    if name in temps and flags&0x80 and flags&0x40: ret(-errno.EEXIST); return
                    if name not in temps and not flags&0x40: ret(-errno.ENOENT); return
                    data=temps.setdefault(name,bytearray()); mode=('r','w','rw')[flags&3]
                    if flags&0x200: data.clear()
                else: ret(-errno.ENOENT); return
                fd=nextfd; nextfd+=1; fds[fd]=[data,0,mode]; ret(fd); return
            if n==3:
                if a not in fds or 'r' not in fds[a][2]: ret(-errno.EBADF); return
                data,pos,mode=fds[a]; chunk=data[pos:pos+c]; uc.mem_write(b,bytes(chunk)); fds[a][1]+=len(chunk); ret(len(chunk)); return
            if n==4:
                if c>16*1024*1024: ret(-errno.EFBIG); return
                data=bytes(uc.mem_read(b,c));
                if a in (1,2): (sys.stdout.buffer if a==1 else sys.stderr.buffer).write(data)
                elif a in fds and 'w' in fds[a][2]:
                    pos=fds[a][1]
                    if pos+c>32*1024*1024: ret(-errno.EFBIG); return
                    if pos>len(fds[a][0]): fds[a][0].extend(bytes(pos-len(fds[a][0])))
                    fds[a][0][pos:pos+c]=data; fds[a][1]+=c
                else: ret(-errno.EBADF); return
                ret(c); return
            if n==6: fds.pop(a,None); ret(0); return
            if n==10:
                name=cstr(a)
                if name in temps: del temps[name]; ret(0)
                else: ret(-errno.ENOENT)
                return
            if n in (197,195,196,300):
                if n==197: fd=a; dest=b; length=len(fds[fd][0]) if fd in fds else 0
                else:
                    name=cstr(a if n!=300 else b); dest=b if n!=300 else c
                    if name in temps: length=len(temps[name])
                    elif name=='/input.i': length=infile.stat().st_size
                    elif name=='/output.s': length=len(output)
                    else: ret(-errno.ENOENT); return
                buf=bytearray(96); struct.pack_into('<I',buf,16,0o100644); struct.pack_into('<I',buf,20,1); struct.pack_into('<q',buf,44,length); struct.pack_into('<I',buf,52,4096); uc.mem_write(dest,bytes(buf)); ret(0); return
            if n==140:
                if a not in fds: ret(-errno.EBADF); return
                data,pos,mode=fds[a]; off=struct.unpack('<q',pack(c,b))[0]; pos=([0,pos,len(data)][e])+off
                if pos<0: ret(-errno.EINVAL); return
                fds[a][1]=pos; uc.mem_write(d,struct.pack('<q',pos)); ret(0); return
            if n in (20,224): ret(1234); return
            if n in (24,47,49,50,199,200,201,202): ret(1000); return
            if n in (33,85,54): ret(-errno.ENOENT if n!=54 else -errno.ENOTTY); return
            if n in (355,): uc.mem_write(a,bytes((i%256 for i in range(b)))); ret(b); return
            if n in (76,191): uc.mem_write(b,pack(16*1024*1024,16*1024*1024)); ret(0); return
            if n==75: ret(0); return
            if n==403: uc.mem_write(b,struct.pack("<QQ",1,0)); ret(0); return
            if n==265: uc.mem_write(b,pack(1,0)); ret(0); return
            if n==78: uc.mem_write(a,pack(1,0)); ret(0); return
            if n==340:
                if d: uc.mem_write(d,struct.pack("<QQ",16*1024*1024,16*1024*1024))
                ret(0); return
            if n==122:
                uc.mem_write(a,b''.join(x.ljust(65,b'\0') for x in [b'Linux',b'cc1-emulated',b'5.10.0',b'local',b'i686',b'local'])); ret(0); return
            raise ValueError(f'unimplemented syscall {n} ({a:x},{b:x},{c:x})')
        except Exception as exc: failure=str(exc); uc.emu_stop()
    u.hook_add(UC_HOOK_INTR,syscall)
    u.hook_add(UC_HOOK_MEM_INVALID,lambda uc,access,addr,size,val,user: (print("invalid",hex(addr),"esp",hex(uc.reg_read(UC_X86_REG_ESP)),"ss",hex(uc.reg_read(UC_X86_REG_SS)),file=sys.stderr),False)[1])
    try: u.emu_start(entry,0,timeout=12_000_000,count=200_000_000)
    except UcError as exc: failure=f'{exc} at {u.reg_read(UC_X86_REG_EIP):08x}'
    if failure or exitcode!=0: raise RuntimeError(f'{failure or "guest exit/limit"}; exit={exitcode}; recent syscalls={trace[-24:]}')
    if not output: raise RuntimeError('compiler produced no output')
    with outfile.open("xb") as f: f.write(output)
if __name__=='__main__':
    try: main(sys.argv[1:])
    except Exception as e: print('cc1 runner:',e,file=sys.stderr); sys.exit(1)
