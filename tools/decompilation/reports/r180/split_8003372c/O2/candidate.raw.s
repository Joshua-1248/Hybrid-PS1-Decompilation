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
	.globl	split_8003372c

	.extern	draw_angle, 2
	.extern	draw_shade, 2

	.text
	.text
	.ent	split_8003372c
split_8003372c:
	.frame	$sp,48,$31		# vars= 0, regs= 7/0, args= 16, extra= 0
	.mask	0x803f0000,-8
	.fmask	0x00000000,0
	subu	$sp,$sp,48
	sw	$21,36($sp)
	move	$21,$4
	move	$6,$0
	li	$4,-2146959360			# 0x80080000
	ori	$4,$4,0xf91c
	li	$5,-2146893824			# 0x80090000
	#.set	volatile
	lhu	$2,draw_angle
	#.set	novolatile
	li	$3,-32768			# 0xffff8000
	sw	$31,40($sp)
	sw	$20,32($sp)
	sw	$19,28($sp)
	sw	$18,24($sp)
	sw	$17,20($sp)
	sw	$16,16($sp)
	xori	$2,$2,0x8000
	addu	$2,$2,$3
	sll	$2,$2,4
	addu	$2,$2,$4
	#.set	volatile
	lw	$2,0($2)
	#.set	novolatile
	ori	$5,$5,0xe774
	srl	$3,$2,9
	srl	$2,$2,31
	subu	$2,$0,$2
	sll	$2,$2,23
	or	$3,$3,$2
	addu	$3,$3,128
	#.set	volatile
	sh	$3,draw_shade
	#.set	novolatile
	#.set	volatile
	lw	$2,0($5)
	#.set	novolatile
	#nop
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L9
	move	$18,$0
	.set	macro
	.set	reorder

	move	$19,$0
	li	$4,-4097			# 0xffffefff
	move	$3,$0
$L13:
	#.set	volatile
	lw	$2,-2146508076($3)
	#.set	novolatile
	addu	$19,$19,1
	and	$2,$2,$4
	#.set	volatile
	sw	$2,-2146508076($3)
	#.set	novolatile
	sltu	$2,$19,234
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L13
	addu	$3,$3,124
	.set	macro
	.set	reorder

$L9:
	move	$17,$21
	#.set	volatile
	lhu	$2,0($17)
	#.set	novolatile
	#nop
	andi	$2,$2,0x8000
	bne	$2,$0,$L52
$L19:
	#.set	volatile
	lhu	$2,0($17)
	#.set	novolatile
	addu	$17,$17,2
	andi	$2,$2,0xffff
	sll	$3,$2,1
	addu	$3,$3,$2
	sll	$3,$3,2
	addu	$3,$3,$2
	sll	$3,$3,3
	#.set	volatile
	sw	$0,-2146077180($3)
	#.set	novolatile
	#.set	volatile
	sh	$6,-2146077212($3)
	#.set	novolatile
	#.set	volatile
	lhu	$2,0($17)
	#.set	novolatile
	#nop
	andi	$2,$2,0x8000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L19
	addu	$6,$6,1
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L52
	move	$17,$21
	.set	macro
	.set	reorder

$L25:
	#.set	volatile
	lhu	$3,0($17)
	#.set	novolatile
	#nop
	andi	$3,$3,0xffff
	sll	$2,$3,1
	addu	$2,$2,$3
	sll	$2,$2,2
	addu	$2,$2,$3
	sll	$2,$2,3
	#.set	volatile
	lw	$16,-2146077184($2)
	#.set	novolatile
	#nop
	.set	noreorder
	.set	nomacro
	beq	$16,$0,$L24
	li	$2,-2146893824			# 0x80090000
	.set	macro
	.set	reorder

$L53:
	ori	$2,$2,0xe774
	#.set	volatile
	lw	$2,0($2)
	#.set	novolatile
	#nop
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L31
	sltu	$2,$18,40
	.set	macro
	.set	reorder

	beq	$2,$0,$L31
	#.set	volatile
	lw	$2,4($16)
	#.set	novolatile
	addu	$18,$18,1
	ori	$2,$2,0x1000
	#.set	volatile
	sw	$2,4($16)
	#.set	novolatile
$L31:
	#.set	volatile
	lw	$2,4($16)
	#.set	novolatile
	#nop
	andi	$2,$2,0x4000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L32
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	ecd_draw_room
	move	$5,$17
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	j	$L33
	move	$4,$2
	.set	macro
	.set	reorder

$L32:
	#.set	volatile
	lhu	$2,18($16)
	#.set	novolatile
	#nop
	andi	$4,$2,0xffff
$L33:
	andi	$3,$4,0xffff
	xori	$3,$3,0x8000
	li	$2,-32768			# 0xffff8000
	addu	$3,$3,$2
	sll	$2,$3,1
	addu	$2,$2,$3
	sll	$2,$2,2
	addu	$2,$2,$3
	sll	$2,$2,3
	#.set	volatile
	lw	$3,-2146077180($2)
	#.set	novolatile
	#nop
	#.set	volatile
	sw	$3,0($16)
	#.set	novolatile
	#.set	volatile
	sw	$16,-2146077180($2)
	#.set	novolatile
	#.set	volatile
	lw	$16,32($16)
	#.set	novolatile
	#nop
	.set	noreorder
	.set	nomacro
	bne	$16,$0,$L53
	li	$2,-2146893824			# 0x80090000
	.set	macro
	.set	reorder

$L24:
	addu	$17,$17,2
$L52:
	#.set	volatile
	lhu	$2,0($17)
	#.set	novolatile
	#nop
	andi	$2,$2,0x8000
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L25
	move	$19,$0
	.set	macro
	.set	reorder

	li	$20,-32768			# 0xffff8000
	move	$18,$0
$L41:
	li	$3,-2146566144			# 0x800e0000
	ori	$3,$3,0xbd20
	#.set	volatile
	lbu	$2,-2146517724($18)
	#.set	novolatile
	#nop
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L40
	addu	$16,$18,$3
	.set	macro
	.set	reorder

	#.set	volatile
	lhu	$2,-2146517710($18)
	#.set	novolatile
	#.set	volatile
	lhu	$3,-2146517722($18)
	#.set	novolatile
	xori	$2,$2,0x8000
	.set	noreorder
	.set	nomacro
	beq	$3,$0,$L44
	addu	$4,$2,$20
	.set	macro
	.set	reorder

	sll	$2,$4,1
	addu	$2,$2,$4
	sll	$2,$2,2
	addu	$2,$2,$4
	sll	$2,$2,3
	#.set	volatile
	lhu	$2,-2146077212($2)
	#.set	novolatile
	#nop
	xori	$2,$2,0x8000
	addu	$2,$2,$20
	sll	$2,$2,1
	addu	$17,$21,$2
	#.set	volatile
	lhu	$2,0($17)
	#.set	novolatile
	#nop
	xori	$2,$2,0x8000
	addu	$2,$2,$20
	.set	noreorder
	.set	nomacro
	bne	$2,$4,$L40
	move	$4,$16
	.set	macro
	.set	reorder

	.set	noreorder
	.set	nomacro
	jal	secondary_draw_room
	move	$5,$17
	.set	macro
	.set	reorder

	andi	$2,$2,0xffff
	xori	$2,$2,0x8000
	addu	$4,$2,$20
$L44:
	sll	$2,$4,1
	addu	$2,$2,$4
	sll	$2,$2,2
	addu	$2,$2,$4
	sll	$2,$2,3
	#.set	volatile
	lw	$3,-2146077180($2)
	#.set	novolatile
	#nop
	#.set	volatile
	sw	$3,0($16)
	#.set	novolatile
	#.set	volatile
	sw	$16,-2146077180($2)
	#.set	novolatile
$L40:
	addu	$19,$19,1
	sltu	$2,$19,140
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L41
	addu	$18,$18,36
	.set	macro
	.set	reorder

	lw	$31,40($sp)
	lw	$21,36($sp)
	lw	$20,32($sp)
	lw	$19,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	addu	$sp,$sp,48
	j	$31
	.end	split_8003372c
