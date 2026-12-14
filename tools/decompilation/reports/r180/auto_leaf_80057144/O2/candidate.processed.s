
.file	1 "/input.i"




gcc2_compiled.:
__gnu_compiled_c:
.text
.align	2
.globl	auto_leaf_80057144

.text
.text
.ent	auto_leaf_80057144
.set	noreorder
auto_leaf_80057144:
.frame	$sp,8,$31		# vars= 8, regs= 0/0, args= 0, extra= 0
.mask	0x00000000,0
.fmask	0x00000000,0
subu	$sp,$sp,8
addu	$13,$4,$zero
addu	$12,$5,$zero
li	$4,-2146893824			# 0x80090000
ori	$4,$4,0xe888
li	$2,-2146893824			# 0x80090000
ori	$2,$2,0xe860
lw	$3,0($4)
#nop # DEBUG: 'lw	$2,0($2)' does not load from $3
lw	$2,0($2)
nop # DEBUG: Reuse of '$2'. 'sltu	$3,$3,$2' does not use $at
sltu	$3,$3,$2
beq	$3,$0,$L23
addu	$10,$7,$zero

li	$8,-2146107392			# 0x80150000
ori	$8,$8,0x6dbc
andi	$3,$6,0xffff
lw	$9,0($4)
#nop # DEBUG: 'xori	$3,$3,0x8000' does not load from $9
xori	$3,$3,0x8000
addu	$2,$9,40
sw	$2,0($4)
li	$2,0x00000009		# 9
sb	$2,3($9)
li	$2,0x0000002e		# 46
sb	$2,7($9)
li	$2,-32768			# 0xffff8000
addu	$3,$3,$2
sll	$2,$3,2
addu	$2,$2,$3
sll	$11,$2,2
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146427494)
addu	$at,$11,$at
lhu	$5,%lo(-2146427494)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'lhu	$3,-2146427492($11)' does not load from $5
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146427492)
addu	$at,$11,$at
lhu	$3,%lo(-2146427492)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'lhu	$7,-2146427490($11)' does not load from $3
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146427490)
addu	$at,$11,$at
lhu	$7,%lo(-2146427490)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'lhu	$6,-2146427488($11)' does not load from $7
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146427488)
addu	$at,$11,$at
lhu	$6,%lo(-2146427488)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'andi	$5,$5,0xffff' does not load from $6
andi	$5,$5,0xffff
andi	$7,$7,0xffff
addu	$4,$5,$7
addu	$4,$4,-1
andi	$3,$3,0xffff
andi	$6,$6,0xffff
addu	$2,$3,$6
addu	$2,$2,-1
sll	$7,$7,1
sb	$5,12($9)
sb	$3,13($9)
sb	$4,20($9)
sb	$3,21($9)
sb	$5,28($9)
sb	$2,29($9)
sb	$4,36($9)
sb	$2,37($9)
lw	$3,0($8)
#nop # DEBUG: 'sll	$6,$6,1' does not load from $3
sll	$6,$6,1
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146919324)
addu	$at,$3,$at
lbu	$2,%lo(-2146919324)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'slt	$3,$3,21' does not load from $2
slt	$3,$3,21
xori	$2,$2,0x0080
addu	$2,$2,-128
bne	$3,$0,$L33
addu	$12,$12,$2

srl	$2,$7,1
addu	$7,$7,$2
srl	$2,$6,1
addu	$6,$6,$2
$L33:
li	$2,-2146107392			# 0x80150000
ori	$2,$2,0x6efc
lw	$4,0($2)
#nop # DEBUG: 'srl	$2,$7,1' does not load from $4
srl	$2,$7,1
subu	$13,$13,$2
li	$5,-2147483648			# 0x80000000
bgez	$4,$L35
addu	$2,$4,$zero

subu	$2,$0,$4
$L35:
subu	$10,$10,$2
andi	$2,$10,0x8000
beq	$2,$0,$L37
nop  # DEBUG: branch/jump
li	$10,0x00000008		# 8
$L37:
subu	$12,$12,$6
sll	$4,$4,2
srl	$2,$4,1
and	$3,$4,$5
or	$2,$2,$3
addu	$3,$2,$zero
and	$2,$3,$5
beq	$2,$0,$L40
subu	$8,$13,$4

subu	$3,$0,$3
$L40:
li	$4,-2146893824			# 0x80090000
ori	$4,$4,0xe78c
addu	$3,$12,$3
addu	$2,$8,$7
sh	$8,8($9)
sh	$3,10($9)
sh	$2,16($9)
sh	$3,18($9)
addu	$3,$12,$6
addu	$2,$13,$7
li	$5,0x00ff0000		# 16711680
sh	$13,24($9)
sh	$3,26($9)
sh	$2,32($9)
sh	$3,34($9)
sb	$10,4($9)
sb	$10,5($9)
sb	$10,6($9)
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146427498)
addu	$at,$11,$at
lhu	$2,%lo(-2146427498)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'ori	$5,$5,0xffff' does not load from $2
ori	$5,$5,0xffff
sh	$2,14($9)
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146427496)
addu	$at,$11,$at
lhu	$2,%lo(-2146427496)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'li	$6,-16777216			# 0xff000000' does not load from $2
li	$6,-16777216			# 0xff000000
sh	$2,22($9)
lw	$4,0($4)
#nop # DEBUG: 'lw	$3,0($9)' does not load from $4
lw	$3,0($9)
#nop # DEBUG: 'lw	$2,124($4)' does not load from $3
lw	$2,124($4)
#nop # DEBUG: 'and	$3,$3,$6' does not load from $2
and	$3,$3,$6
and	$2,$2,$5
or	$3,$3,$2
sw	$3,0($9)
lw	$2,124($4)
#nop # DEBUG: 'and	$5,$9,$5' does not load from $2
and	$5,$9,$5
and	$2,$2,$6
or	$2,$2,$5
sw	$2,124($4)
$L23:
addu	$sp,$sp,8
j	$31
nop  # DEBUG: branch/jump
.end	auto_leaf_80057144
