
.file	1 "/input.i"




gcc2_compiled.:
__gnu_compiled_c:
.text
.align	2
.globl	auto_leaf_80027db4

.text
.text
.ent	auto_leaf_80027db4
.set	noreorder
auto_leaf_80027db4:
.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, extra= 0
.mask	0x00000000,0
.fmask	0x00000000,0
slt	$2,$4,10
bne	$2,$0,$L2
addu	$2,$4,48

addu	$2,$4,55
$L2:
j	$31
andi	$2,$2,0x00ff

.end	auto_leaf_80027db4
