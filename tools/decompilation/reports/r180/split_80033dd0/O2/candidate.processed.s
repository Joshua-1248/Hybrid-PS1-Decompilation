
.file	1 "/input.i"




gcc2_compiled.:
__gnu_compiled_c:
.text
.align	2
.globl	split_80033dd0

.extern	entity_free_count, 4

.text
.text
.ent	split_80033dd0
.set	noreorder
split_80033dd0:
.frame	$sp,40,$31		# vars= 0, regs= 5/0, args= 16, extra= 0
.mask	0x800f0000,-8
.fmask	0x00000000,0
subu	$sp,$sp,40
sw	$17,20($sp)
addu	$17,$0,$zero
sw	$19,28($sp)
li	$19,-32768			# 0xffff8000
sw	$16,16($sp)
addu	$16,$0,$zero
sw	$31,32($sp)
sw	$18,24($sp)
$L10:
li	$3,-2146566144			# 0x800e0000
ori	$3,$3,0xe2d0
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508076)
addu	$at,$16,$at
lw	$2,%lo(-2146508076)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$2'. 'beq	$2,$0,$L9' does not use $at
beq	$2,$0,$L9
addu	$18,$16,$3

# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508060)
addu	$at,$16,$at
lhu	$4,%lo(-2146508060)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'lhu	$5,-2146508058($16)' does not load from $4
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508058)
addu	$at,$16,$at
lhu	$5,%lo(-2146508058)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'xori	$4,$4,0x8000' does not load from $5
xori	$4,$4,0x8000
addu	$4,$4,$19
xori	$5,$5,0x8000
jal	room_lookup
addu	$5,$5,$19

bgez	$2,$L15
nop  # DEBUG: branch/jump
beq	$17,$0,$L15
nop  # DEBUG: branch/jump
li	$2,0x000000ff		# 255
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508076)
addu	$at,$16,$at
sw	$0,%lo(-2146508076)($at)
.set	at
# EXPAND_AT END
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508054)
addu	$at,$16,$at
sh	$2,%lo(-2146508054)($at)
.set	at
# EXPAND_AT END
j	$L47
addu	$17,$17,1

$L15:
sh	$2,18($18)
sw	$0,32($18)
sw	$0,0($18)
$L9:
addu	$17,$17,1
$L47:
sltu	$2,$17,234
bne	$2,$0,$L10
addu	$16,$16,124

sw	$0,entity_free_count
li	$17,0x00000001		# 1
li	$6,0x000000ff		# 255
li	$5,-2146828288			# 0x800a0000
ori	$5,$5,0x09c0
li	$4,0x0000007c		# 124
$L20:
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508076)
addu	$at,$4,$at
lw	$2,%lo(-2146508076)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$2'. 'beq	$2,$0,$L23' does not use $at
beq	$2,$0,$L23
nop  # DEBUG: branch/jump
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508054)
addu	$at,$4,$at
lhu	$2,%lo(-2146508054)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$2'. 'bne	$2,$6,$L19' does not use $at
bne	$2,$6,$L19
nop  # DEBUG: branch/jump
$L23:
lw	$3,entity_free_count
nop # DEBUG: Reuse of '$3'. 'sll	$2,$3,1' does not use $at
sll	$2,$3,1
addu	$2,$2,$5
addu	$3,$3,1
sh	$17,0($2)
sw	$3,entity_free_count
$L19:
addu	$17,$17,1
sltu	$2,$17,234
bne	$2,$0,$L20
addu	$4,$4,124

addu	$17,$0,$zero
addu	$3,$0,$zero
$L28:
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077184)
addu	$at,$3,$at
sw	$0,%lo(-2146077184)($at)
.set	at
# EXPAND_AT END
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077180)
addu	$at,$3,$at
sw	$0,%lo(-2146077180)($at)
.set	at
# EXPAND_AT END
addu	$17,$17,1
sltu	$2,$17,1024
bne	$2,$0,$L28
addu	$3,$3,104

addu	$17,$0,$zero
li	$6,-32768			# 0xffff8000
li	$5,-2146566144			# 0x800e0000
ori	$5,$5,0xe2d0
addu	$4,$0,$zero
$L35:
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508076)
addu	$at,$4,$at
lw	$2,%lo(-2146508076)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$2'. 'beq	$2,$0,$L34' does not use $at
beq	$2,$0,$L34
nop  # DEBUG: branch/jump
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508062)
addu	$at,$4,$at
lhu	$2,%lo(-2146508062)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$2'. 'xori	$2,$2,0x8000' does not use $at
xori	$2,$2,0x8000
addu	$2,$2,$6
sll	$3,$2,1
addu	$3,$3,$2
sll	$3,$3,2
addu	$3,$3,$2
sll	$3,$3,3
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077184)
addu	$at,$3,$at
lw	$2,%lo(-2146077184)($at)
.set	at
# EXPAND_AT END
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508048)
addu	$at,$4,$at
sw	$2,%lo(-2146508048)($at)
.set	at
# EXPAND_AT END
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077184)
addu	$at,$3,$at
sw	$5,%lo(-2146077184)($at)
.set	at
# EXPAND_AT END
$L34:
addu	$5,$5,124
addu	$17,$17,1
sltu	$2,$17,234
bne	$2,$0,$L35
addu	$4,$4,124

addu	$17,$0,$zero
li	$16,-2146566144			# 0x800e0000
ori	$16,$16,0xe2d0
$L44:
jal	entity_initialize
addu	$4,$16,$zero

addu	$17,$17,1
sltu	$2,$17,234
bne	$2,$0,$L44
addu	$16,$16,124

lw	$31,32($sp)
#nop # DEBUG: 'lw	$19,28($sp)' does not load from $31
lw	$19,28($sp)
#nop # DEBUG: 'lw	$18,24($sp)' does not load from $19
lw	$18,24($sp)
#nop # DEBUG: 'lw	$17,20($sp)' does not load from $18
lw	$17,20($sp)
#nop # DEBUG: 'lw	$16,16($sp)' does not load from $17
lw	$16,16($sp)
#nop # DEBUG: 'addu	$sp,$sp,40' does not load from $16
addu	$sp,$sp,40
j	$31
nop  # DEBUG: branch/jump
.end	split_80033dd0
