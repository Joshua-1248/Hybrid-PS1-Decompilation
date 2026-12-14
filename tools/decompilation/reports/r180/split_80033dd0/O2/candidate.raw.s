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
	.globl	split_80033dd0

	.extern	entity_free_count, 4

	.text
	.text
	.ent	split_80033dd0
split_80033dd0:
	.frame	$sp,40,$31		# vars= 0, regs= 5/0, args= 16, extra= 0
	.mask	0x800f0000,-8
	.fmask	0x00000000,0
	subu	$sp,$sp,40
	sw	$17,20($sp)
	move	$17,$0
	sw	$19,28($sp)
	li	$19,-32768			# 0xffff8000
	sw	$16,16($sp)
	move	$16,$0
	sw	$31,32($sp)
	sw	$18,24($sp)
$L10:
	li	$3,-2146566144			# 0x800e0000
	ori	$3,$3,0xe2d0
	#.set	volatile
	lw	$2,-2146508076($16)
	#.set	novolatile
	#nop
	.set	noreorder
	.set	nomacro
	beq	$2,$0,$L9
	addu	$18,$16,$3
	.set	macro
	.set	reorder

	#.set	volatile
	lhu	$4,-2146508060($16)
	#.set	novolatile
	#.set	volatile
	lhu	$5,-2146508058($16)
	#.set	novolatile
	xori	$4,$4,0x8000
	addu	$4,$4,$19
	xori	$5,$5,0x8000
	.set	noreorder
	.set	nomacro
	jal	room_lookup
	addu	$5,$5,$19
	.set	macro
	.set	reorder

	bgez	$2,$L15
	beq	$17,$0,$L15
	li	$2,0x000000ff		# 255
	#.set	volatile
	sw	$0,-2146508076($16)
	#.set	novolatile
	#.set	volatile
	sh	$2,-2146508054($16)
	#.set	novolatile
	.set	noreorder
	.set	nomacro
	j	$L47
	addu	$17,$17,1
	.set	macro
	.set	reorder

$L15:
	#.set	volatile
	sh	$2,18($18)
	#.set	novolatile
	#.set	volatile
	sw	$0,32($18)
	#.set	novolatile
	#.set	volatile
	sw	$0,0($18)
	#.set	novolatile
$L9:
	addu	$17,$17,1
$L47:
	sltu	$2,$17,234
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L10
	addu	$16,$16,124
	.set	macro
	.set	reorder

	#.set	volatile
	sw	$0,entity_free_count
	#.set	novolatile
	li	$17,0x00000001		# 1
	li	$6,0x000000ff		# 255
	li	$5,-2146828288			# 0x800a0000
	ori	$5,$5,0x09c0
	li	$4,0x0000007c		# 124
$L20:
	#.set	volatile
	lw	$2,-2146508076($4)
	#.set	novolatile
	#nop
	beq	$2,$0,$L23
	#.set	volatile
	lhu	$2,-2146508054($4)
	#.set	novolatile
	#nop
	bne	$2,$6,$L19
$L23:
	#.set	volatile
	lw	$3,entity_free_count
	#.set	novolatile
	#nop
	sll	$2,$3,1
	addu	$2,$2,$5
	addu	$3,$3,1
	#.set	volatile
	sh	$17,0($2)
	#.set	novolatile
	#.set	volatile
	sw	$3,entity_free_count
	#.set	novolatile
$L19:
	addu	$17,$17,1
	sltu	$2,$17,234
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L20
	addu	$4,$4,124
	.set	macro
	.set	reorder

	move	$17,$0
	move	$3,$0
$L28:
	#.set	volatile
	sw	$0,-2146077184($3)
	#.set	novolatile
	#.set	volatile
	sw	$0,-2146077180($3)
	#.set	novolatile
	addu	$17,$17,1
	sltu	$2,$17,1024
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L28
	addu	$3,$3,104
	.set	macro
	.set	reorder

	move	$17,$0
	li	$6,-32768			# 0xffff8000
	li	$5,-2146566144			# 0x800e0000
	ori	$5,$5,0xe2d0
	move	$4,$0
$L35:
	#.set	volatile
	lw	$2,-2146508076($4)
	#.set	novolatile
	#nop
	beq	$2,$0,$L34
	#.set	volatile
	lhu	$2,-2146508062($4)
	#.set	novolatile
	#nop
	xori	$2,$2,0x8000
	addu	$2,$2,$6
	sll	$3,$2,1
	addu	$3,$3,$2
	sll	$3,$3,2
	addu	$3,$3,$2
	sll	$3,$3,3
	#.set	volatile
	lw	$2,-2146077184($3)
	#.set	novolatile
	#nop
	#.set	volatile
	sw	$2,-2146508048($4)
	#.set	novolatile
	#.set	volatile
	sw	$5,-2146077184($3)
	#.set	novolatile
$L34:
	addu	$5,$5,124
	addu	$17,$17,1
	sltu	$2,$17,234
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L35
	addu	$4,$4,124
	.set	macro
	.set	reorder

	move	$17,$0
	li	$16,-2146566144			# 0x800e0000
	ori	$16,$16,0xe2d0
$L44:
	.set	noreorder
	.set	nomacro
	jal	entity_initialize
	move	$4,$16
	.set	macro
	.set	reorder

	addu	$17,$17,1
	sltu	$2,$17,234
	.set	noreorder
	.set	nomacro
	bne	$2,$0,$L44
	addu	$16,$16,124
	.set	macro
	.set	reorder

	lw	$31,32($sp)
	lw	$19,28($sp)
	lw	$18,24($sp)
	lw	$17,20($sp)
	lw	$16,16($sp)
	addu	$sp,$sp,40
	j	$31
	.end	split_80033dd0
