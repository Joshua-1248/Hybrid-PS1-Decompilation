
.file	1 "/input.i"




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
.set	noreorder
split_8003372c:
.frame	$sp,48,$31		# vars= 0, regs= 7/0, args= 16, extra= 0
.mask	0x803f0000,-8
.fmask	0x00000000,0
subu	$sp,$sp,48
sw	$21,36($sp)
addu	$21,$4,$zero
addu	$6,$0,$zero
li	$4,-2146959360			# 0x80080000
ori	$4,$4,0xf91c
li	$5,-2146893824			# 0x80090000
lhu	$2,draw_angle
#nop # DEBUG: 'li	$3,-32768			# 0xffff8000' does not load from $2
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
lw	$2,0($2)
#nop # DEBUG: 'ori	$5,$5,0xe774' does not load from $2
ori	$5,$5,0xe774
srl	$3,$2,9
srl	$2,$2,31
subu	$2,$0,$2
sll	$2,$2,23
or	$3,$3,$2
addu	$3,$3,128
sh	$3,draw_shade
lw	$2,0($5)
nop # DEBUG: Reuse of '$2'. 'beq	$2,$0,$L9' does not use $at
beq	$2,$0,$L9
addu	$18,$0,$zero

addu	$19,$0,$zero
li	$4,-4097			# 0xffffefff
addu	$3,$0,$zero
$L13:
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508076)
addu	$at,$3,$at
lw	$2,%lo(-2146508076)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'addu	$19,$19,1' does not load from $2
addu	$19,$19,1
and	$2,$2,$4
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146508076)
addu	$at,$3,$at
sw	$2,%lo(-2146508076)($at)
.set	at
# EXPAND_AT END
sltu	$2,$19,234
bne	$2,$0,$L13
addu	$3,$3,124

$L9:
addu	$17,$21,$zero
lhu	$2,0($17)
nop # DEBUG: Reuse of '$2'. 'andi	$2,$2,0x8000' does not use $at
andi	$2,$2,0x8000
bne	$2,$0,$L52
nop  # DEBUG: branch/jump
$L19:
lhu	$2,0($17)
#nop # DEBUG: 'addu	$17,$17,2' does not load from $2
addu	$17,$17,2
andi	$2,$2,0xffff
sll	$3,$2,1
addu	$3,$3,$2
sll	$3,$3,2
addu	$3,$3,$2
sll	$3,$3,3
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077180)
addu	$at,$3,$at
sw	$0,%lo(-2146077180)($at)
.set	at
# EXPAND_AT END
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077212)
addu	$at,$3,$at
sh	$6,%lo(-2146077212)($at)
.set	at
# EXPAND_AT END
lhu	$2,0($17)
nop # DEBUG: Reuse of '$2'. 'andi	$2,$2,0x8000' does not use $at
andi	$2,$2,0x8000
beq	$2,$0,$L19
addu	$6,$6,1

j	$L52
addu	$17,$21,$zero

$L25:
lhu	$3,0($17)
nop # DEBUG: Reuse of '$3'. 'andi	$3,$3,0xffff' does not use $at
andi	$3,$3,0xffff
sll	$2,$3,1
addu	$2,$2,$3
sll	$2,$2,2
addu	$2,$2,$3
sll	$2,$2,3
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077184)
addu	$at,$2,$at
lw	$16,%lo(-2146077184)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$16'. 'beq	$16,$0,$L24' does not use $at
beq	$16,$0,$L24
li	$2,-2146893824			# 0x80090000

$L53:
ori	$2,$2,0xe774
lw	$2,0($2)
nop # DEBUG: Reuse of '$2'. 'beq	$2,$0,$L31' does not use $at
beq	$2,$0,$L31
sltu	$2,$18,40

beq	$2,$0,$L31
nop  # DEBUG: branch/jump
lw	$2,4($16)
#nop # DEBUG: 'addu	$18,$18,1' does not load from $2
addu	$18,$18,1
ori	$2,$2,0x1000
sw	$2,4($16)
$L31:
lw	$2,4($16)
nop # DEBUG: Reuse of '$2'. 'andi	$2,$2,0x4000' does not use $at
andi	$2,$2,0x4000
beq	$2,$0,$L32
addu	$4,$16,$zero

jal	ecd_draw_room
addu	$5,$17,$zero

j	$L33
addu	$4,$2,$zero

$L32:
lhu	$2,18($16)
nop # DEBUG: Reuse of '$2'. 'andi	$4,$2,0xffff' does not use $at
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
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077180)
addu	$at,$2,$at
lw	$3,%lo(-2146077180)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$3'. 'sw	$3,0($16)' does not use $at
sw	$3,0($16)
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077180)
addu	$at,$2,$at
sw	$16,%lo(-2146077180)($at)
.set	at
# EXPAND_AT END
lw	$16,32($16)
nop # DEBUG: Reuse of '$16'. 'bne	$16,$0,$L53' does not use $at
bne	$16,$0,$L53
li	$2,-2146893824			# 0x80090000

$L24:
addu	$17,$17,2
$L52:
lhu	$2,0($17)
nop # DEBUG: Reuse of '$2'. 'andi	$2,$2,0x8000' does not use $at
andi	$2,$2,0x8000
beq	$2,$0,$L25
addu	$19,$0,$zero

li	$20,-32768			# 0xffff8000
addu	$18,$0,$zero
$L41:
li	$3,-2146566144			# 0x800e0000
ori	$3,$3,0xbd20
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146517724)
addu	$at,$18,$at
lbu	$2,%lo(-2146517724)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$2'. 'beq	$2,$0,$L40' does not use $at
beq	$2,$0,$L40
addu	$16,$18,$3

# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146517710)
addu	$at,$18,$at
lhu	$2,%lo(-2146517710)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'lhu	$3,-2146517722($18)' does not load from $2
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146517722)
addu	$at,$18,$at
lhu	$3,%lo(-2146517722)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'xori	$2,$2,0x8000' does not load from $3
xori	$2,$2,0x8000
beq	$3,$0,$L44
addu	$4,$2,$20

sll	$2,$4,1
addu	$2,$2,$4
sll	$2,$2,2
addu	$2,$2,$4
sll	$2,$2,3
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077212)
addu	$at,$2,$at
lhu	$2,%lo(-2146077212)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$2'. 'xori	$2,$2,0x8000' does not use $at
xori	$2,$2,0x8000
addu	$2,$2,$20
sll	$2,$2,1
addu	$17,$21,$2
lhu	$2,0($17)
nop # DEBUG: Reuse of '$2'. 'xori	$2,$2,0x8000' does not use $at
xori	$2,$2,0x8000
addu	$2,$2,$20
bne	$2,$4,$L40
addu	$4,$16,$zero

jal	secondary_draw_room
addu	$5,$17,$zero

andi	$2,$2,0xffff
xori	$2,$2,0x8000
addu	$4,$2,$20
$L44:
sll	$2,$4,1
addu	$2,$2,$4
sll	$2,$2,2
addu	$2,$2,$4
sll	$2,$2,3
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077180)
addu	$at,$2,$at
lw	$3,%lo(-2146077180)($at)
.set	at
# EXPAND_AT END
nop # DEBUG: Reuse of '$3'. 'sw	$3,0($16)' does not use $at
sw	$3,0($16)
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146077180)
addu	$at,$2,$at
sw	$16,%lo(-2146077180)($at)
.set	at
# EXPAND_AT END
$L40:
addu	$19,$19,1
sltu	$2,$19,140
bne	$2,$0,$L41
addu	$18,$18,36

lw	$31,40($sp)
#nop # DEBUG: 'lw	$21,36($sp)' does not load from $31
lw	$21,36($sp)
#nop # DEBUG: 'lw	$20,32($sp)' does not load from $21
lw	$20,32($sp)
#nop # DEBUG: 'lw	$19,28($sp)' does not load from $20
lw	$19,28($sp)
#nop # DEBUG: 'lw	$18,24($sp)' does not load from $19
lw	$18,24($sp)
#nop # DEBUG: 'lw	$17,20($sp)' does not load from $18
lw	$17,20($sp)
#nop # DEBUG: 'lw	$16,16($sp)' does not load from $17
lw	$16,16($sp)
#nop # DEBUG: 'addu	$sp,$sp,48' does not load from $16
addu	$sp,$sp,48
j	$31
nop  # DEBUG: branch/jump
.end	split_8003372c
