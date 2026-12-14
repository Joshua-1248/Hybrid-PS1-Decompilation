
.file	1 "/input.i"




gcc2_compiled.:
__gnu_compiled_c:
.text
.align	2
.globl	split_800354c0

.text
.text
.ent	split_800354c0
.set	noreorder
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
lw	$2,0($2)
nop # DEBUG: Reuse of '$2'. 'andi	$2,$2,0x001f' does not use $at
andi	$2,$2,0x001f
bne	$2,$0,$L59
addu	$17,$0,$zero

li	$20,-32768			# 0xffff8000
addu	$19,$0,$zero
$L13:
li	$2,-2146107392			# 0x80150000
ori	$2,$2,0x75a0
addu	$18,$19,$2
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077216)
addu	$at,$19,$at
lw	$2,%lo(-2146077216)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'li	$3,0x00400000		# 4194304' does not load from $2
li	$3,0x00400000		# 4194304
and	$2,$2,$3
beq	$2,$0,$L12
nop  # DEBUG: branch/jump
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077202)
addu	$at,$19,$at
lhu	$2,%lo(-2146077202)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'j	$L60' does not load from $2
j	$L60
xori	$2,$2,0x8000

$L20:
li	$4,-2146828288			# 0x800a0000
ori	$4,$4,0x0b94
addu	$2,$2,$5
sll	$2,$2,2
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146825316)
addu	$at,$2,$at
lhu	$3,%lo(-2146825316)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'addu	$16,$2,$4' does not load from $3
addu	$16,$2,$4
li	$2,0x00000200		# 512
andi	$3,$3,0x0600
bne	$3,$2,$L21
nop  # DEBUG: branch/jump
lbu	$2,0($16)
#nop # DEBUG: 'lw	$4,96($18)' does not load from $2
lw	$4,96($18)
nop # DEBUG: Reuse of '$4'. 'beq	$4,$0,$L21' does not use $at
beq	$4,$0,$L21
andi	$3,$2,0x00ff

$L25:
lhu	$2,26($4)
nop # DEBUG: Reuse of '$2'. 'xori	$2,$2,0x8000' does not use $at
xori	$2,$2,0x8000
addu	$2,$2,$20
bne	$2,$3,$L24
nop  # DEBUG: branch/jump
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
jal	entity_free
or	$4,$2,$4

j	$L21
nop  # DEBUG: branch/jump
$L24:
lw	$4,32($4)
nop # DEBUG: Reuse of '$4'. 'bne	$4,$0,$L25' does not use $at
bne	$4,$0,$L25
nop  # DEBUG: branch/jump
$L21:
lhu	$2,10($16)
nop # DEBUG: Reuse of '$2'. 'xori	$2,$2,0x8000' does not use $at
xori	$2,$2,0x8000
$L60:
addu	$5,$2,$20
bgez	$5,$L20
sll	$2,$5,1

li	$3,-4259840			# 0xffbf0000
lw	$2,64($18)
#nop # DEBUG: 'ori	$3,$3,0xffff' does not load from $2
ori	$3,$3,0xffff
and	$2,$2,$3
sw	$2,64($18)
$L12:
addu	$17,$17,1
sltu	$2,$17,1024
bne	$2,$0,$L13
addu	$19,$19,104

addu	$17,$0,$zero
$L59:
li	$4,-4097			# 0xffffefff
addu	$3,$0,$zero
$L37:
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508076)
addu	$at,$3,$at
lw	$2,%lo(-2146508076)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'addu	$17,$17,1' does not load from $2
addu	$17,$17,1
and	$2,$2,$4
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508076)
addu	$at,$3,$at
sw	$2,%lo(-2146508076)($at)
.set	at
# EXPAND_AT END
sltu	$2,$17,234
bne	$2,$0,$L37
addu	$3,$3,124

li	$2,-2146566144			# 0x800e0000
ori	$2,$2,0xe2e2
li	$19,-2146107392			# 0x80150000
lhu	$4,0($2)
#nop # DEBUG: 'li	$16,-32768			# 0xffff8000' does not load from $4
li	$16,-32768			# 0xffff8000
xori	$4,$4,0x8000
jal	room_order
addu	$4,$4,$16

addu	$17,$2,$zero
lhu	$2,0($17)
nop # DEBUG: Reuse of '$2'. 'xori	$2,$2,0x8000' does not use $at
xori	$2,$2,0x8000
addu	$5,$2,$16
bltz	$5,$L57
ori	$19,$19,0x1348

$L45:
li	$2,-2146107392			# 0x80150000
ori	$2,$2,0x75a0
sll	$3,$5,1
addu	$3,$3,$5
sll	$3,$3,2
addu	$3,$3,$5
sll	$4,$3,3
lbu	$3,0($19)
nop # DEBUG: Reuse of '$3'. 'bne	$3,$0,$L47' does not use $at
bne	$3,$0,$L47
addu	$18,$4,$2

# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077184)
addu	$at,$4,$at
lw	$4,%lo(-2146077184)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$4'. 'beq	$4,$0,$L47' does not use $at
beq	$4,$0,$L47
nop  # DEBUG: branch/jump
$L51:
lw	$2,4($4)
nop # DEBUG: Reuse of '$2'. 'ori	$2,$2,0x1000' does not use $at
ori	$2,$2,0x1000
sw	$2,4($4)
lw	$4,32($4)
nop # DEBUG: Reuse of '$4'. 'bne	$4,$0,$L51' does not use $at
bne	$4,$0,$L51
nop  # DEBUG: branch/jump
$L47:
lw	$2,64($18)
#nop # DEBUG: 'li	$3,0x00400000		# 4194304' does not load from $2
li	$3,0x00400000		# 4194304
and	$2,$2,$3
bne	$2,$0,$L44
addu	$4,$18,$zero

jal	room_activate
addu	$5,$0,$zero

$L44:
addu	$17,$17,2
lhu	$3,0($17)
#nop # DEBUG: 'li	$2,-32768			# 0xffff8000' does not load from $3
li	$2,-32768			# 0xffff8000
xori	$3,$3,0x8000
addu	$5,$3,$2
bgez	$5,$L45
addu	$19,$19,1

$L57:
lw	$31,36($sp)
#nop # DEBUG: 'lw	$20,32($sp)' does not load from $31
lw	$20,32($sp)
#nop # DEBUG: 'lw	$19,28($sp)' does not load from $20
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
.end	split_800354c0
