
.file	1 "/input.i"




gcc2_compiled.:
__gnu_compiled_c:
.text
.align	2
.globl	stream_read_u8

.text
.text
.ent	stream_read_u8
.set	noreorder
stream_read_u8:
.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, extra= 0
.mask	0x00000000,0
.fmask	0x00000000,0
lw	$3,0($4)
nop # DEBUG: Reuse of '$3'. 'addu	$2,$3,1' does not use $at
addu	$2,$3,1
sw	$2,0($4)
lbu	$2,0($3)
#nop # DEBUG: 'j	$31' does not load from $2
j	$31
nop  # DEBUG: branch/jump
.end	stream_read_u8
