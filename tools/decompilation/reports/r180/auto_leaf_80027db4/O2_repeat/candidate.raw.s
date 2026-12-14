	.file	1 "/input.i"

 # GNU C 2.7.2 [AL 1.1, MM 40] Sony Playstation compiled by GNU C

 # Cc1 defaults:
 # -mgas -msoft-float

 # Cc1 arguments (-G value = 8, Cpu = R3000, ISA = 1):
 # -quiet -O2 -o

gcc2_compiled.:
__gnu_compiled_c:
	.text
	.align	2
	.globl	auto_leaf_80027db4

	.text
	.text
	.ent	auto_leaf_80027db4
auto_leaf_80027db4:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, extra= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	slt	$2,$4,10
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L2
	addu	$2,$4,48
	.set	macro
	.set	reorder

	addu	$2,$4,55
$L2:
	.set	noreorder
	.set	nomacro
	j	$31
	andi	$2,$2,0x00ff
	.set	macro
	.set	reorder

	.end	auto_leaf_80027db4
