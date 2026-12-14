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
	.globl	auto_leaf_80057144

	.text
	.text
	.ent	auto_leaf_80057144
auto_leaf_80057144:
	.frame	$sp,8,$31		# vars= 8, regs= 0/0, args= 0, extra= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	subu	$sp,$sp,8
	move	$13,$4
	move	$12,$5
	li	$4,-2146893824			# 0x80090000
	ori	$4,$4,0xe888
	li	$2,-2146893824			# 0x80090000
	ori	$2,$2,0xe860
	#.set	volatile
	lw	$3,0($4)
	#.set	novolatile
	#.set	volatile
	lw	$2,0($2)
	#.set	novolatile
	#nop
	sltu	$3,$3,$2
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L23
	move	$10,$7
	.set	macro
	.set	reorder

	li	$8,-2146107392			# 0x80150000
	ori	$8,$8,0x6dbc
	andi	$3,$6,0xffff
	#.set	volatile
	lw	$9,0($4)
	#.set	novolatile
	xori	$3,$3,0x8000
	addu	$2,$9,40
	#.set	volatile
	sw	$2,0($4)
	#.set	novolatile
	li	$2,0x00000009		# 9
	#.set	volatile
	sb	$2,3($9)
	#.set	novolatile
	li	$2,0x0000002e		# 46
	#.set	volatile
	sb	$2,7($9)
	#.set	novolatile
	li	$2,-32768			# 0xffff8000
	addu	$3,$3,$2
	sll	$2,$3,2
	addu	$2,$2,$3
	sll	$11,$2,2
	#.set	volatile
	lhu	$5,-2146427494($11)
	#.set	novolatile
	#.set	volatile
	lhu	$3,-2146427492($11)
	#.set	novolatile
	#.set	volatile
	lhu	$7,-2146427490($11)
	#.set	novolatile
	#.set	volatile
	lhu	$6,-2146427488($11)
	#.set	novolatile
	andi	$5,$5,0xffff
	andi	$7,$7,0xffff
	addu	$4,$5,$7
	addu	$4,$4,-1
	andi	$3,$3,0xffff
	andi	$6,$6,0xffff
	addu	$2,$3,$6
	addu	$2,$2,-1
	sll	$7,$7,1
	#.set	volatile
	sb	$5,12($9)
	#.set	novolatile
	#.set	volatile
	sb	$3,13($9)
	#.set	novolatile
	#.set	volatile
	sb	$4,20($9)
	#.set	novolatile
	#.set	volatile
	sb	$3,21($9)
	#.set	novolatile
	#.set	volatile
	sb	$5,28($9)
	#.set	novolatile
	#.set	volatile
	sb	$2,29($9)
	#.set	novolatile
	#.set	volatile
	sb	$4,36($9)
	#.set	novolatile
	#.set	volatile
	sb	$2,37($9)
	#.set	novolatile
	#.set	volatile
	lw	$3,0($8)
	#.set	novolatile
	sll	$6,$6,1
	#.set	volatile
	lbu	$2,-2146919324($3)
	#.set	novolatile
	slt	$3,$3,21
	xori	$2,$2,0x0080
	addu	$2,$2,-128
	.set	noreorder
	.set	nomacro
	bne	$3,$0,$L33
	addu	$12,$12,$2
	.set	macro
	.set	reorder

	srl	$2,$7,1
	addu	$7,$7,$2
	srl	$2,$6,1
	addu	$6,$6,$2
$L33:
	li	$2,-2146107392			# 0x80150000
	ori	$2,$2,0x6efc
	#.set	volatile
	lw	$4,0($2)
	#.set	novolatile
	srl	$2,$7,1
	subu	$13,$13,$2
	li	$5,-2147483648			# 0x80000000
	.set	noreorder
	.set	nomacro
	bgez	$4,$L35
	move	$2,$4
	.set	macro
	.set	reorder

	subu	$2,$0,$4
$L35:
	subu	$10,$10,$2
	andi	$2,$10,0x8000
	beq	$2,$0,$L37
	li	$10,0x00000008		# 8
$L37:
	subu	$12,$12,$6
	sll	$4,$4,2
	srl	$2,$4,1
	and	$3,$4,$5
	or	$2,$2,$3
	move	$3,$2
	and	$2,$3,$5
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L40
	subu	$8,$13,$4
	.set	macro
	.set	reorder

	subu	$3,$0,$3
$L40:
	li	$4,-2146893824			# 0x80090000
	ori	$4,$4,0xe78c
	addu	$3,$12,$3
	addu	$2,$8,$7
	#.set	volatile
	sh	$8,8($9)
	#.set	novolatile
	#.set	volatile
	sh	$3,10($9)
	#.set	novolatile
	#.set	volatile
	sh	$2,16($9)
	#.set	novolatile
	#.set	volatile
	sh	$3,18($9)
	#.set	novolatile
	addu	$3,$12,$6
	addu	$2,$13,$7
	li	$5,0x00ff0000		# 16711680
	#.set	volatile
	sh	$13,24($9)
	#.set	novolatile
	#.set	volatile
	sh	$3,26($9)
	#.set	novolatile
	#.set	volatile
	sh	$2,32($9)
	#.set	novolatile
	#.set	volatile
	sh	$3,34($9)
	#.set	novolatile
	#.set	volatile
	sb	$10,4($9)
	#.set	novolatile
	#.set	volatile
	sb	$10,5($9)
	#.set	novolatile
	#.set	volatile
	sb	$10,6($9)
	#.set	novolatile
	#.set	volatile
	lhu	$2,-2146427498($11)
	#.set	novolatile
	ori	$5,$5,0xffff
	#.set	volatile
	sh	$2,14($9)
	#.set	novolatile
	#.set	volatile
	lhu	$2,-2146427496($11)
	#.set	novolatile
	li	$6,-16777216			# 0xff000000
	#.set	volatile
	sh	$2,22($9)
	#.set	novolatile
	#.set	volatile
	lw	$4,0($4)
	#.set	novolatile
	#.set	volatile
	lw	$3,0($9)
	#.set	novolatile
	#.set	volatile
	lw	$2,124($4)
	#.set	novolatile
	and	$3,$3,$6
	and	$2,$2,$5
	or	$3,$3,$2
	#.set	volatile
	sw	$3,0($9)
	#.set	novolatile
	#.set	volatile
	lw	$2,124($4)
	#.set	novolatile
	and	$5,$9,$5
	and	$2,$2,$6
	or	$2,$2,$5
	#.set	volatile
	sw	$2,124($4)
	#.set	novolatile
$L23:
	addu	$sp,$sp,8
	j	$31
	.end	auto_leaf_80057144
