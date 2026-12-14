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
	.globl	auto_func_80023818

	.text
	.text
	.ent	auto_func_80023818
auto_func_80023818:
	.frame	$sp,56,$31		# vars= 0, regs= 10/0, args= 16, extra= 0
	.mask	0xc0ff0000,-4
	.fmask	0x00000000,0
	subu	$sp,$sp,56
	sw	$17,20($sp)
	move	$17,$4
	sw	$18,24($sp)
	li	$18,-32768			# 0xffff8000
	li	$8,-2146959360			# 0x80080000
	ori	$8,$8,0xf91c
	sw	$31,52($sp)
	sw	$fp,48($sp)
	sw	$23,44($sp)
	sw	$22,40($sp)
	sw	$21,36($sp)
	sw	$20,32($sp)
	sw	$19,28($sp)
	sw	$16,16($sp)
	#.set	volatile
	lhu	$6,68($17)
	#.set	novolatile
	#.set	volatile
	lhu	$4,82($17)
	#.set	novolatile
	#.set	volatile
	lhu	$3,80($17)
	#.set	novolatile
	xori	$6,$6,0x8000
	addu	$6,$6,$18
	xori	$3,$3,0x8000
	addu	$3,$3,$18
	mult	$3,$6
	xori	$4,$4,0x8000
	addu	$4,$4,$18
	sll	$2,$4,2
	addu	$2,$2,$8
	#.set	volatile
	lw	$2,0($2)
	#.set	novolatile
	move	$fp,$5
	srl	$5,$2,4
	srl	$2,$2,31
	subu	$2,$0,$2
	sll	$2,$2,28
	or	$5,$5,$2
	mflo	$3
	#nop
	#nop
	srl	$7,$3,2
	srl	$3,$3,31
	subu	$3,$0,$3
	sll	$3,$3,30
	or	$7,$7,$3
	mult	$5,$7
	li	$2,0x00000400		# 1024
	subu	$2,$2,$4
	andi	$2,$2,0x0fff
	sll	$2,$2,2
	addu	$2,$2,$8
	#.set	volatile
	lw	$3,0($2)
	#.set	novolatile
	#.set	volatile
	lhu	$2,78($17)
	#.set	novolatile
	mflo	$5
	#nop
	xori	$2,$2,0x8000
	addu	$2,$2,$18
	mult	$2,$6
	move	$20,$0
	move	$19,$0
	srl	$4,$3,4
	srl	$3,$3,31
	subu	$3,$0,$3
	sll	$3,$3,28
	or	$4,$4,$3
	srl	$6,$5,1
	mflo	$11
	#nop
	srl	$5,$5,31
	sll	$5,$5,31
	mult	$4,$7
	#.set	volatile
	lhu	$7,18($17)
	#.set	novolatile
	#.set	volatile
	lhu	$8,88($17)
	#.set	novolatile
	#.set	volatile
	lhu	$9,90($17)
	#.set	novolatile
	#.set	volatile
	lw	$2,56($17)
	#.set	novolatile
	or	$6,$6,$5
	addu	$2,$2,$6
	#.set	volatile
	sw	$2,44($17)
	#.set	novolatile
	#.set	volatile
	lw	$2,64($17)
	#.set	novolatile
	sll	$3,$11,9
	addu	$2,$2,$3
	#.set	volatile
	sw	$2,52($17)
	#.set	novolatile
	#.set	volatile
	lw	$2,60($17)
	#.set	novolatile
	mflo	$4
	#nop
	#nop
	srl	$3,$4,1
	srl	$4,$4,31
	sll	$4,$4,31
	or	$3,$3,$4
	addu	$2,$2,$3
	#.set	volatile
	sw	$2,48($17)
	#.set	novolatile
	#.set	volatile
	lhu	$2,54($17)
	#.set	novolatile
	andi	$23,$7,0xffff
	#.set	volatile
	sh	$2,24($17)
	#.set	novolatile
	#.set	volatile
	lhu	$2,46($17)
	#.set	novolatile
	andi	$21,$8,0xffff
	#.set	volatile
	sh	$2,20($17)
	#.set	novolatile
	#.set	volatile
	lhu	$2,50($17)
	#.set	novolatile
	andi	$22,$9,0xffff
	#.set	volatile
	sh	$2,22($17)
	#.set	novolatile
	li	$2,0x00000001		# 1
	bne	$fp,$2,$L16
	#.set	volatile
	lw	$16,100($17)
	#.set	novolatile
	#.set	volatile
	lw	$20,64($17)
	#.set	novolatile
	#.set	volatile
	lhu	$2,86($17)
	#.set	novolatile
	#nop
	xori	$2,$2,0x8000
	addu	$19,$2,-32767
	#.set	volatile
	lhu	$2,20($17)
	#.set	novolatile
	#.set	volatile
	lhu	$4,20($16)
	#.set	novolatile
	xori	$2,$2,0x8000
	xori	$4,$4,0x8000
	subu	$4,$2,$4
	#.set	volatile
	lhu	$2,22($17)
	#.set	novolatile
	#.set	volatile
	lhu	$5,22($16)
	#.set	novolatile
	xori	$2,$2,0x8000
	xori	$5,$5,0x8000
	.set	noreorder
	.set	nomacro
	jal	distance_2d
	subu	$5,$2,$5
	.set	macro
	.set	reorder

	li	$3,-2146959360			# 0x80080000
	ori	$3,$3,0xfc3c
	#.set	volatile
	lw	$4,52($16)
	#.set	novolatile
	#.set	volatile
	lw	$3,0($3)
	#.set	novolatile
	#nop
	mult	$3,$2
	li	$6,-2147483648			# 0x80000000
	li	$2,0x00280000		# 2621440
	#.set	volatile
	lhu	$3,90($17)
	#.set	novolatile
	addu	$4,$4,$2
	xori	$3,$3,0x8000
	addu	$3,$3,$18
	addu	$3,$3,$19
	mflo	$10
	#nop
	#nop
	subu	$5,$4,$10
	srl	$4,$5,16
	srl	$2,$5,31
	subu	$2,$0,$2
	sll	$2,$2,16
	or	$4,$4,$2
	#.set	volatile
	lhu	$2,88($17)
	#.set	novolatile
	xor	$4,$4,$6
	xori	$2,$2,0x8000
	addu	$7,$2,$18
	xor	$2,$3,$6
	sltu	$2,$4,$2
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L39
	xor	$2,$7,$6
	.set	macro
	.set	reorder

	sll	$5,$3,16
$L39:
	sltu	$2,$2,$4
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L40
	srl	$3,$5,16
	.set	macro
	.set	reorder

	sll	$5,$7,16
	srl	$3,$5,16
$L40:
	srl	$2,$5,31
	subu	$2,$0,$2
	sll	$2,$2,16
	or	$7,$3,$2
	#.set	volatile
	lw	$4,64($17)
	#.set	novolatile
	xor	$2,$5,$6
	#.set	volatile
	sh	$7,106($17)
	#.set	novolatile
	xor	$3,$4,$6
	sltu	$2,$2,$3
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L30
	subu	$2,$4,$5
	.set	macro
	.set	reorder

	srl	$3,$2,16
	srl	$2,$2,31
	subu	$2,$0,$2
	sll	$2,$2,16
	.set	noreorder
	.set	nomacro
	j	$L33
	or	$3,$3,$2
	.set	macro
	.set	reorder

$L30:
	subu	$2,$5,$4
	srl	$3,$2,16
	srl	$2,$2,31
	subu	$2,$0,$2
	sll	$2,$2,16
	or	$3,$3,$2
	#.set	volatile
	sw	$5,52($17)
	#.set	novolatile
	#.set	volatile
	sw	$5,64($17)
	#.set	novolatile
	#.set	volatile
	sh	$7,24($17)
	#.set	novolatile
$L33:
	#.set	volatile
	lhu	$2,86($17)
	#.set	novolatile
	#nop
	addu	$2,$2,$3
	#.set	volatile
	sh	$2,86($17)
	#.set	novolatile
$L16:
	.set	noreorder
	.set	nomacro
	jal	collision_check
	move	$4,$17
	.set	macro
	.set	reorder

	move	$3,$2
	li	$2,0x00000001		# 1
	bne	$fp,$2,$L36
	#.set	volatile
	sh	$19,86($17)
	#.set	novolatile
	#.set	volatile
	sw	$20,64($17)
	#.set	novolatile
$L36:
	#.set	volatile
	sh	$21,88($17)
	#.set	novolatile
	#.set	volatile
	sh	$22,90($17)
	#.set	novolatile
	#.set	volatile
	sh	$23,18($17)
	#.set	novolatile
	#.set	volatile
	lw	$2,56($17)
	#.set	novolatile
	#nop
	#.set	volatile
	sw	$2,44($17)
	#.set	novolatile
	#.set	volatile
	lw	$2,60($17)
	#.set	novolatile
	#nop
	#.set	volatile
	sw	$2,48($17)
	#.set	novolatile
	#.set	volatile
	lw	$2,64($17)
	#.set	novolatile
	#nop
	#.set	volatile
	sw	$2,52($17)
	#.set	novolatile
	#.set	volatile
	lhu	$2,58($17)
	#.set	novolatile
	#nop
	#.set	volatile
	sh	$2,20($17)
	#.set	novolatile
	#.set	volatile
	lhu	$2,62($17)
	#.set	novolatile
	#nop
	#.set	volatile
	sh	$2,22($17)
	#.set	novolatile
	#.set	volatile
	lhu	$2,66($17)
	#.set	novolatile
	#nop
	#.set	volatile
	sh	$2,24($17)
	#.set	novolatile
	andi	$2,$3,0xffff
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L37
	li	$2,0x00000001		# 1
	.set	macro
	.set	reorder

	move	$2,$0
	#.set	volatile
	lw	$3,4($17)
	#.set	novolatile
	li	$4,0x00020000		# 131072
	or	$3,$3,$4
	#.set	volatile
	sw	$3,4($17)
	#.set	novolatile
$L37:
	lw	$31,52($sp)
	lw	$fp,48($sp)
	lw	$23,44($sp)
	lw	$22,40($sp)
	lw	$21,36($sp)
	lw	$20,32($sp)
	lw	$19,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	addu	$sp,$sp,56
	j	$31
	.end	auto_func_80023818
