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
	.globl	auto_leaf_80059084

	.text
	.text
	.ent	auto_leaf_80059084
auto_leaf_80059084:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, extra= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	move	$12,$5
	li	$11,-2146893824			# 0x80090000
	ori	$11,$11,0xe888
	li	$3,-2146828288			# 0x800a0000
	ori	$3,$3,0x5e40
	li	$14,-2146893824			# 0x80090000
	sll	$10,$4,3
	ori	$14,$14,0xe78c
	#.set	volatile
	lw	$8,0($11)
	#.set	novolatile
	addu	$3,$10,$3
	addu	$2,$8,40
	#.set	volatile
	sw	$2,0($11)
	#.set	novolatile
	li	$2,0x00000009		# 9
	#.set	volatile
	sb	$2,3($8)
	#.set	novolatile
	li	$2,0x0000002d		# 45
	#.set	volatile
	sb	$2,7($8)
	#.set	novolatile
	#.set	volatile
	lbu	$2,-2146804158($10)
	#.set	novolatile
	#.set	volatile
	lbu	$5,-2146804157($10)
	#.set	novolatile
	#.set	volatile
	lbu	$3,0($3)
	#.set	novolatile
	andi	$9,$2,0x00ff
	andi	$3,$3,0x00ff
	addu	$4,$3,$9
	#.set	volatile
	lbu	$2,-2146804159($10)
	#.set	novolatile
	andi	$5,$5,0x00ff
	#.set	volatile
	sb	$3,12($8)
	#.set	novolatile
	andi	$2,$2,0x00ff
	#.set	volatile
	sb	$2,13($8)
	#.set	novolatile
	#.set	volatile
	sb	$4,20($8)
	#.set	novolatile
	#.set	volatile
	sb	$2,21($8)
	#.set	novolatile
	addu	$2,$2,$5
	#.set	volatile
	sb	$3,28($8)
	#.set	novolatile
	#.set	volatile
	sb	$2,29($8)
	#.set	novolatile
	#.set	volatile
	sb	$4,36($8)
	#.set	novolatile
	#.set	volatile
	sb	$2,37($8)
	#.set	novolatile
	#.set	volatile
	lw	$2,0($14)
	#.set	novolatile
	#nop
	#.set	volatile
	lw	$2,152($2)
	#.set	novolatile
	li	$25,0x00000280		# 640
	.set	noreorder
	.set	nomacro
	bne	$2,$25,$L55
	addu	$13,$12,$9
	.set	macro
	.set	reorder

	sll	$9,$9,1
	addu	$13,$12,$9
$L55:
	addu	$3,$6,$5
	#.set	volatile
	sh	$12,8($8)
	#.set	novolatile
	#.set	volatile
	sh	$6,10($8)
	#.set	novolatile
	#.set	volatile
	sh	$13,16($8)
	#.set	novolatile
	#.set	volatile
	sh	$6,18($8)
	#.set	novolatile
	#.set	volatile
	sh	$12,24($8)
	#.set	novolatile
	#.set	volatile
	sh	$3,26($8)
	#.set	novolatile
	#.set	volatile
	sh	$13,32($8)
	#.set	novolatile
	#.set	volatile
	sh	$3,34($8)
	#.set	novolatile
	#.set	volatile
	lhu	$2,5660($7)
	#.set	novolatile
	li	$7,0x00ff0000		# 16711680
	ori	$7,$7,0xffff
	li	$24,0x00000003		# 3
	li	$15,0x00000040		# 64
	li	$9,0x00000054		# 84
	addu	$6,$6,1
	#.set	volatile
	sh	$2,14($8)
	#.set	novolatile
	#.set	volatile
	lhu	$2,-2146804156($10)
	#.set	novolatile
	addu	$12,$3,-1
	#.set	volatile
	sh	$2,22($8)
	#.set	novolatile
	#.set	volatile
	lw	$4,0($11)
	#.set	novolatile
	li	$10,-16777216			# 0xff000000
	addu	$2,$4,16
	#.set	volatile
	sw	$2,0($11)
	#.set	novolatile
	addu	$2,$13,-1
	#.set	volatile
	sb	$24,3($4)
	#.set	novolatile
	#.set	volatile
	sb	$15,7($4)
	#.set	novolatile
	#.set	volatile
	sb	$9,4($4)
	#.set	novolatile
	#.set	volatile
	sb	$9,5($4)
	#.set	novolatile
	#.set	volatile
	sb	$9,6($4)
	#.set	novolatile
	#.set	volatile
	sh	$2,8($4)
	#.set	novolatile
	#.set	volatile
	sh	$6,10($4)
	#.set	novolatile
	#.set	volatile
	sh	$2,12($4)
	#.set	novolatile
	#.set	volatile
	sh	$12,14($4)
	#.set	novolatile
	#.set	volatile
	lw	$5,0($14)
	#.set	novolatile
	#.set	volatile
	lw	$3,0($4)
	#.set	novolatile
	#.set	volatile
	lw	$2,128($5)
	#.set	novolatile
	and	$3,$3,$10
	and	$2,$2,$7
	or	$3,$3,$2
	#.set	volatile
	sw	$3,0($4)
	#.set	novolatile
	#.set	volatile
	lw	$2,128($5)
	#.set	novolatile
	and	$4,$4,$7
	and	$2,$2,$10
	or	$2,$2,$4
	#.set	volatile
	sw	$2,128($5)
	#.set	novolatile
	#.set	volatile
	lw	$3,0($11)
	#.set	novolatile
	#nop
	addu	$2,$3,16
	#.set	volatile
	sw	$2,0($11)
	#.set	novolatile
	#.set	volatile
	sb	$24,3($3)
	#.set	novolatile
	#.set	volatile
	sb	$15,7($3)
	#.set	novolatile
	#.set	volatile
	sb	$9,4($3)
	#.set	novolatile
	#.set	volatile
	sb	$9,5($3)
	#.set	novolatile
	#.set	volatile
	sb	$9,6($3)
	#.set	novolatile
	#.set	volatile
	sh	$13,8($3)
	#.set	novolatile
	#.set	volatile
	sh	$6,10($3)
	#.set	novolatile
	#.set	volatile
	sh	$13,12($3)
	#.set	novolatile
	#.set	volatile
	sh	$12,14($3)
	#.set	novolatile
	#.set	volatile
	lw	$5,0($14)
	#.set	novolatile
	#.set	volatile
	lw	$4,0($3)
	#.set	novolatile
	#.set	volatile
	lw	$2,128($5)
	#.set	novolatile
	and	$4,$4,$10
	and	$2,$2,$7
	or	$4,$4,$2
	#.set	volatile
	sw	$4,0($3)
	#.set	novolatile
	#.set	volatile
	lw	$2,128($5)
	#.set	novolatile
	and	$3,$3,$7
	and	$2,$2,$10
	or	$2,$2,$3
	#.set	volatile
	sw	$2,128($5)
	#.set	novolatile
	#.set	volatile
	lw	$2,0($14)
	#.set	novolatile
	#nop
	#.set	volatile
	lw	$2,152($2)
	#.set	novolatile
	#nop
	bne	$2,$25,$L47
	#.set	volatile
	lw	$3,0($11)
	#.set	novolatile
	#nop
	addu	$2,$3,16
	#.set	volatile
	sw	$2,0($11)
	#.set	novolatile
	addu	$2,$13,1
	#.set	volatile
	sb	$24,3($3)
	#.set	novolatile
	#.set	volatile
	sb	$15,7($3)
	#.set	novolatile
	#.set	volatile
	sb	$9,4($3)
	#.set	novolatile
	#.set	volatile
	sb	$9,5($3)
	#.set	novolatile
	#.set	volatile
	sb	$9,6($3)
	#.set	novolatile
	#.set	volatile
	sh	$2,8($3)
	#.set	novolatile
	#.set	volatile
	sh	$6,10($3)
	#.set	novolatile
	#.set	volatile
	sh	$2,12($3)
	#.set	novolatile
	#.set	volatile
	sh	$12,14($3)
	#.set	novolatile
	#.set	volatile
	lw	$5,0($14)
	#.set	novolatile
	#.set	volatile
	lw	$4,0($3)
	#.set	novolatile
	#.set	volatile
	lw	$2,128($5)
	#.set	novolatile
	and	$4,$4,$10
	and	$2,$2,$7
	or	$4,$4,$2
	#.set	volatile
	sw	$4,0($3)
	#.set	novolatile
	#.set	volatile
	lw	$2,128($5)
	#.set	novolatile
	and	$3,$3,$7
	and	$2,$2,$10
	or	$2,$2,$3
	#.set	volatile
	sw	$2,128($5)
	#.set	novolatile
$L47:
	#.set	volatile
	lw	$4,0($14)
	#.set	novolatile
	#.set	volatile
	lw	$3,0($8)
	#.set	novolatile
	#.set	volatile
	lw	$2,128($4)
	#.set	novolatile
	and	$3,$3,$10
	and	$2,$2,$7
	or	$3,$3,$2
	#.set	volatile
	sw	$3,0($8)
	#.set	novolatile
	#.set	volatile
	lw	$2,128($4)
	#.set	novolatile
	and	$3,$8,$7
	and	$2,$2,$10
	or	$2,$2,$3
	#.set	volatile
	sw	$2,128($4)
	#.set	novolatile
	j	$31
	.end	auto_leaf_80059084
