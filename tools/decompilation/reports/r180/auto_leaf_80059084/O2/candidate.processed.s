
.file	1 "/input.i"




gcc2_compiled.:
__gnu_compiled_c:
.text
.align	2
.globl	auto_leaf_80059084

.text
.text
.ent	auto_leaf_80059084
.set	noreorder
auto_leaf_80059084:
.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, extra= 0
.mask	0x00000000,0
.fmask	0x00000000,0
addu	$12,$5,$zero
li	$11,-2146893824			# 0x80090000
ori	$11,$11,0xe888
li	$3,-2146828288			# 0x800a0000
ori	$3,$3,0x5e40
li	$14,-2146893824			# 0x80090000
sll	$10,$4,3
ori	$14,$14,0xe78c
lw	$8,0($11)
#nop # DEBUG: 'addu	$3,$10,$3' does not load from $8
addu	$3,$10,$3
addu	$2,$8,40
sw	$2,0($11)
li	$2,0x00000009		# 9
sb	$2,3($8)
li	$2,0x0000002d		# 45
sb	$2,7($8)
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146804158)
addu	$at,$10,$at
lbu	$2,%lo(-2146804158)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'lbu	$5,-2146804157($10)' does not load from $2
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146804157)
addu	$at,$10,$at
lbu	$5,%lo(-2146804157)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'lbu	$3,0($3)' does not load from $5
lbu	$3,0($3)
#nop # DEBUG: 'andi	$9,$2,0x00ff' does not load from $3
andi	$9,$2,0x00ff
andi	$3,$3,0x00ff
addu	$4,$3,$9
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146804159)
addu	$at,$10,$at
lbu	$2,%lo(-2146804159)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'andi	$5,$5,0x00ff' does not load from $2
andi	$5,$5,0x00ff
sb	$3,12($8)
andi	$2,$2,0x00ff
sb	$2,13($8)
sb	$4,20($8)
sb	$2,21($8)
addu	$2,$2,$5
sb	$3,28($8)
sb	$2,29($8)
sb	$4,36($8)
sb	$2,37($8)
lw	$2,0($14)
nop # DEBUG: Reuse of '$2'. 'lw	$2,152($2)' does not use $at
lw	$2,152($2)
#nop # DEBUG: 'li	$25,0x00000280		# 640' does not load from $2
li	$25,0x00000280		# 640
bne	$2,$25,$L55
addu	$13,$12,$9

sll	$9,$9,1
addu	$13,$12,$9
$L55:
addu	$3,$6,$5
sh	$12,8($8)
sh	$6,10($8)
sh	$13,16($8)
sh	$6,18($8)
sh	$12,24($8)
sh	$3,26($8)
sh	$13,32($8)
sh	$3,34($8)
lhu	$2,5660($7)
#nop # DEBUG: 'li	$7,0x00ff0000		# 16711680' does not load from $2
li	$7,0x00ff0000		# 16711680
ori	$7,$7,0xffff
li	$24,0x00000003		# 3
li	$15,0x00000040		# 64
li	$9,0x00000054		# 84
addu	$6,$6,1
sh	$2,14($8)
# EXPAND_AT START
.set	noat
lui	$at,%hi(-2146804156)
addu	$at,$10,$at
lhu	$2,%lo(-2146804156)($at)
.set	at
# EXPAND_AT END
#nop # DEBUG: 'addu	$12,$3,-1' does not load from $2
addu	$12,$3,-1
sh	$2,22($8)
lw	$4,0($11)
#nop # DEBUG: 'li	$10,-16777216			# 0xff000000' does not load from $4
li	$10,-16777216			# 0xff000000
addu	$2,$4,16
sw	$2,0($11)
addu	$2,$13,-1
sb	$24,3($4)
sb	$15,7($4)
sb	$9,4($4)
sb	$9,5($4)
sb	$9,6($4)
sh	$2,8($4)
sh	$6,10($4)
sh	$2,12($4)
sh	$12,14($4)
lw	$5,0($14)
#nop # DEBUG: 'lw	$3,0($4)' does not load from $5
lw	$3,0($4)
#nop # DEBUG: 'lw	$2,128($5)' does not load from $3
lw	$2,128($5)
#nop # DEBUG: 'and	$3,$3,$10' does not load from $2
and	$3,$3,$10
and	$2,$2,$7
or	$3,$3,$2
sw	$3,0($4)
lw	$2,128($5)
#nop # DEBUG: 'and	$4,$4,$7' does not load from $2
and	$4,$4,$7
and	$2,$2,$10
or	$2,$2,$4
sw	$2,128($5)
lw	$3,0($11)
nop # DEBUG: Reuse of '$3'. 'addu	$2,$3,16' does not use $at
addu	$2,$3,16
sw	$2,0($11)
sb	$24,3($3)
sb	$15,7($3)
sb	$9,4($3)
sb	$9,5($3)
sb	$9,6($3)
sh	$13,8($3)
sh	$6,10($3)
sh	$13,12($3)
sh	$12,14($3)
lw	$5,0($14)
#nop # DEBUG: 'lw	$4,0($3)' does not load from $5
lw	$4,0($3)
#nop # DEBUG: 'lw	$2,128($5)' does not load from $4
lw	$2,128($5)
#nop # DEBUG: 'and	$4,$4,$10' does not load from $2
and	$4,$4,$10
and	$2,$2,$7
or	$4,$4,$2
sw	$4,0($3)
lw	$2,128($5)
#nop # DEBUG: 'and	$3,$3,$7' does not load from $2
and	$3,$3,$7
and	$2,$2,$10
or	$2,$2,$3
sw	$2,128($5)
lw	$2,0($14)
nop # DEBUG: Reuse of '$2'. 'lw	$2,152($2)' does not use $at
lw	$2,152($2)
nop # DEBUG: Reuse of '$2'. 'bne	$2,$25,$L47' does not use $at
bne	$2,$25,$L47
nop  # DEBUG: branch/jump
lw	$3,0($11)
nop # DEBUG: Reuse of '$3'. 'addu	$2,$3,16' does not use $at
addu	$2,$3,16
sw	$2,0($11)
addu	$2,$13,1
sb	$24,3($3)
sb	$15,7($3)
sb	$9,4($3)
sb	$9,5($3)
sb	$9,6($3)
sh	$2,8($3)
sh	$6,10($3)
sh	$2,12($3)
sh	$12,14($3)
lw	$5,0($14)
#nop # DEBUG: 'lw	$4,0($3)' does not load from $5
lw	$4,0($3)
#nop # DEBUG: 'lw	$2,128($5)' does not load from $4
lw	$2,128($5)
#nop # DEBUG: 'and	$4,$4,$10' does not load from $2
and	$4,$4,$10
and	$2,$2,$7
or	$4,$4,$2
sw	$4,0($3)
lw	$2,128($5)
#nop # DEBUG: 'and	$3,$3,$7' does not load from $2
and	$3,$3,$7
and	$2,$2,$10
or	$2,$2,$3
sw	$2,128($5)
$L47:
lw	$4,0($14)
#nop # DEBUG: 'lw	$3,0($8)' does not load from $4
lw	$3,0($8)
#nop # DEBUG: 'lw	$2,128($4)' does not load from $3
lw	$2,128($4)
#nop # DEBUG: 'and	$3,$3,$10' does not load from $2
and	$3,$3,$10
and	$2,$2,$7
or	$3,$3,$2
sw	$3,0($8)
lw	$2,128($4)
#nop # DEBUG: 'and	$3,$8,$7' does not load from $2
and	$3,$8,$7
and	$2,$2,$10
or	$2,$2,$3
sw	$2,128($4)
j	$31
nop  # DEBUG: branch/jump
.end	auto_leaf_80059084
