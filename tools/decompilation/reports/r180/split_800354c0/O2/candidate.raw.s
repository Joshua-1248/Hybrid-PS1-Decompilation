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
	.globl	split_800354c0

	.text
	.text
	.ent	split_800354c0
split_800354c0:
	.frame	$sp,40,$31		# vars= 0, regs= 6/0, args= 16, extra= 0
	.mask	0x801f0000,-4
	.fmask	0x00000000,0
	subu	$sp,$sp,40
	li	$2,-2146893824			# 0x80090000
	ori	$2,$2,0xe980
	sw	$31,36($sp)
	sw	$20,32($sp)
	sw	$19,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	#.set	volatile
	lw	$2,0($2)
	#.set	novolatile
	#nop
	andi	$2,$2,0x001f
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L59
	move	$17,$0
	.set	macro
	.set	reorder

	li	$20,-32768			# 0xffff8000
	move	$19,$0
$L13:
	li	$2,-2146107392			# 0x80150000
	ori	$2,$2,0x75a0
	addu	$18,$19,$2
	#.set	volatile
	lw	$2,-2146077216($19)
	#.set	novolatile
	li	$3,0x00400000		# 4194304
	and	$2,$2,$3
	beq	$2,$0,$L12
	#.set	volatile
	lhu	$2,-2146077202($19)
	#.set	novolatile
	.set	noreorder
	.set	nomacro
	j	$L60
	xori	$2,$2,0x8000
	.set	macro
	.set	reorder

$L20:
	li	$4,-2146828288			# 0x800a0000
	ori	$4,$4,0x0b94
	addu	$2,$2,$5
	sll	$2,$2,2
	#.set	volatile
	lhu	$3,-2146825316($2)
	#.set	novolatile
	addu	$16,$2,$4
	li	$2,0x00000200		# 512
	andi	$3,$3,0x0600
	bne	$3,$2,$L21
	#.set	volatile
	lbu	$2,0($16)
	#.set	novolatile
	#.set	volatile
	lw	$4,96($18)
	#.set	novolatile
	#nop
	.set	noreorder
	.set	nomacro
	beq	$4,$0,$L21
	andi	$3,$2,0x00ff
	.set	macro
	.set	reorder

$L25:
	#.set	volatile
	lhu	$2,26($4)
	#.set	novolatile
	#nop
	xori	$2,$2,0x8000
	addu	$2,$2,$20
	bne	$2,$3,$L24
	li	$3,0x7ff10000		# 2146500608
	ori	$3,$3,0x1d30
	addu	$3,$4,$3
	sll	$2,$3,5
	addu	$2,$2,$3
	sll	$2,$2,5
	addu	$4,$2,$3
	sll	$2,$4,15
	addu	$2,$2,$4
	sll	$2,$2,5
	addu	$4,$2,$3
	subu	$4,$0,$4
	sll	$4,$4,14
	srl	$2,$4,16
	srl	$4,$4,31
	subu	$4,$0,$4
	sll	$4,$4,16
	.set	noreorder
	.set	nomacro
	jal	entity_free
	or	$4,$2,$4
	.set	macro
	.set	reorder

	j	$L21
$L24:
	#.set	volatile
	lw	$4,32($4)
	#.set	novolatile
	#nop
	bne	$4,$0,$L25
$L21:
	#.set	volatile
	lhu	$2,10($16)
	#.set	novolatile
	#nop
	xori	$2,$2,0x8000
$L60:
	addu	$5,$2,$20
	.set	noreorder
	.set	nomacro
	bgez	$5,$L20
	sll	$2,$5,1
	.set	macro
	.set	reorder

	li	$3,-4259840			# 0xffbf0000
	#.set	volatile
	lw	$2,64($18)
	#.set	novolatile
	ori	$3,$3,0xffff
	and	$2,$2,$3
	#.set	volatile
	sw	$2,64($18)
	#.set	novolatile
$L12:
	addu	$17,$17,1
	sltu	$2,$17,1024
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L13
	addu	$19,$19,104
	.set	macro
	.set	reorder

	move	$17,$0
$L59:
	li	$4,-4097			# 0xffffefff
	move	$3,$0
$L37:
	#.set	volatile
	lw	$2,-2146508076($3)
	#.set	novolatile
	addu	$17,$17,1
	and	$2,$2,$4
	#.set	volatile
	sw	$2,-2146508076($3)
	#.set	novolatile
	sltu	$2,$17,234
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L37
	addu	$3,$3,124
	.set	macro
	.set	reorder

	li	$2,-2146566144			# 0x800e0000
	ori	$2,$2,0xe2e2
	li	$19,-2146107392			# 0x80150000
	#.set	volatile
	lhu	$4,0($2)
	#.set	novolatile
	li	$16,-32768			# 0xffff8000
	xori	$4,$4,0x8000
	.set	noreorder
	.set	nomacro
	jal	room_order
	addu	$4,$4,$16
	.set	macro
	.set	reorder

	move	$17,$2
	#.set	volatile
	lhu	$2,0($17)
	#.set	novolatile
	#nop
	xori	$2,$2,0x8000
	addu	$5,$2,$16
	.set	noreorder
	.set	nomacro
	bltz	$5,$L57
	ori	$19,$19,0x1348
	.set	macro
	.set	reorder

$L45:
	li	$2,-2146107392			# 0x80150000
	ori	$2,$2,0x75a0
	sll	$3,$5,1
	addu	$3,$3,$5
	sll	$3,$3,2
	addu	$3,$3,$5
	sll	$4,$3,3
	#.set	volatile
	lbu	$3,0($19)
	#.set	novolatile
	#nop
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L47
	addu	$18,$4,$2
	.set	macro
	.set	reorder

	#.set	volatile
	lw	$4,-2146077184($4)
	#.set	novolatile
	#nop
	beq	$4,$0,$L47
$L51:
	#.set	volatile
	lw	$2,4($4)
	#.set	novolatile
	#nop
	ori	$2,$2,0x1000
	#.set	volatile
	sw	$2,4($4)
	#.set	novolatile
	#.set	volatile
	lw	$4,32($4)
	#.set	novolatile
	#nop
	bne	$4,$0,$L51
$L47:
	#.set	volatile
	lw	$2,64($18)
	#.set	novolatile
	li	$3,0x00400000		# 4194304
	and	$2,$2,$3
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L44
	move	$4,$18
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	room_activate
	move	$5,$0
	.set	macro
	.set	reorder

$L44:
	addu	$17,$17,2
	#.set	volatile
	lhu	$3,0($17)
	#.set	novolatile
	li	$2,-32768			# 0xffff8000
	xori	$3,$3,0x8000
	addu	$5,$3,$2
	.set	noreorder
	.set	nomacro
	bgez	$5,$L45
	addu	$19,$19,1
	.set	macro
	.set	reorder

$L57:
	lw	$31,36($sp)
	lw	$20,32($sp)
	lw	$19,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	addu	$sp,$sp,40
	j	$31
	.end	split_800354c0
