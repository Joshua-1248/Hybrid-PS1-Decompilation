
.file	1 "/input.i"




gcc2_compiled.:
__gnu_compiled_c:
.text
.align	2
.globl	auto_func_80023818

.text
.text
.ent	auto_func_80023818
.set	noreorder
auto_func_80023818:
.frame	$sp,56,$31		# vars= 0, regs= 10/0, args= 16, extra= 0
.mask	0xc0ff0000,-4
.fmask	0x00000000,0
subu	$sp,$sp,56
sw	$17,20($sp)
addu	$17,$4,$zero
sw	$18,24($sp)
li	$18,-32768			# 0xffff8000
li	$8,-2146959360			# 0x80080000
ori	$8,$8,0xf91c
sw	$31,52($sp)
sw	$fp,48($sp)
sw	$23,44($sp)
sw	$22,40($sp)
sw	$21,36($sp)
sw	$20,32($sp)
sw	$19,28($sp)
sw	$16,16($sp)
lhu	$6,68($17)
#nop # DEBUG: 'lhu	$4,82($17)' does not load from $6
lhu	$4,82($17)
#nop # DEBUG: 'lhu	$3,80($17)' does not load from $4
lhu	$3,80($17)
#nop # DEBUG: 'xori	$6,$6,0x8000' does not load from $3
xori	$6,$6,0x8000
addu	$6,$6,$18
xori	$3,$3,0x8000
addu	$3,$3,$18
mult	$3,$6
xori	$4,$4,0x8000
addu	$4,$4,$18
sll	$2,$4,2
addu	$2,$2,$8
lw	$2,0($2)
#nop # DEBUG: 'move	$fp,$5' does not load from $2
addu	$fp,$5,$zero
srl	$5,$2,4
srl	$2,$2,31
subu	$2,$0,$2
sll	$2,$2,28
or	$5,$5,$2
mflo	$3
srl	$7,$3,2
srl	$3,$3,31
subu	$3,$0,$3
sll	$3,$3,30
or	$7,$7,$3
mult	$5,$7
li	$2,0x00000400		# 1024
subu	$2,$2,$4
andi	$2,$2,0x0fff
sll	$2,$2,2
addu	$2,$2,$8
lw	$3,0($2)
#nop # DEBUG: 'lhu	$2,78($17)' does not load from $3
lhu	$2,78($17)
#nop # DEBUG: 'mflo	$5' does not load from $2
mflo	$5
xori	$2,$2,0x8000
addu	$2,$2,$18
mult	$2,$6
addu	$20,$0,$zero
addu	$19,$0,$zero
srl	$4,$3,4
srl	$3,$3,31
subu	$3,$0,$3
sll	$3,$3,28
or	$4,$4,$3
srl	$6,$5,1
mflo	$11
srl	$5,$5,31
sll	$5,$5,31
mult	$4,$7
lhu	$7,18($17)
#nop # DEBUG: 'lhu	$8,88($17)' does not load from $7
lhu	$8,88($17)
#nop # DEBUG: 'lhu	$9,90($17)' does not load from $8
lhu	$9,90($17)
#nop # DEBUG: 'lw	$2,56($17)' does not load from $9
lw	$2,56($17)
#nop # DEBUG: 'or	$6,$6,$5' does not load from $2
or	$6,$6,$5
addu	$2,$2,$6
sw	$2,44($17)
lw	$2,64($17)
#nop # DEBUG: 'sll	$3,$11,9' does not load from $2
sll	$3,$11,9
addu	$2,$2,$3
sw	$2,52($17)
lw	$2,60($17)
#nop # DEBUG: 'mflo	$4' does not load from $2
mflo	$4
srl	$3,$4,1
srl	$4,$4,31
sll	$4,$4,31
or	$3,$3,$4
addu	$2,$2,$3
sw	$2,48($17)
lhu	$2,54($17)
#nop # DEBUG: 'andi	$23,$7,0xffff' does not load from $2
andi	$23,$7,0xffff
sh	$2,24($17)
lhu	$2,46($17)
#nop # DEBUG: 'andi	$21,$8,0xffff' does not load from $2
andi	$21,$8,0xffff
sh	$2,20($17)
lhu	$2,50($17)
#nop # DEBUG: 'andi	$22,$9,0xffff' does not load from $2
andi	$22,$9,0xffff
sh	$2,22($17)
li	$2,0x00000001		# 1
bne	$fp,$2,$L16
nop  # DEBUG: branch/jump
lw	$16,100($17)
#nop # DEBUG: 'lw	$20,64($17)' does not load from $16
lw	$20,64($17)
#nop # DEBUG: 'lhu	$2,86($17)' does not load from $20
lhu	$2,86($17)
nop # DEBUG: Reuse of '$2'. 'xori	$2,$2,0x8000' does not use $at
xori	$2,$2,0x8000
addu	$19,$2,-32767
lhu	$2,20($17)
#nop # DEBUG: 'lhu	$4,20($16)' does not load from $2
lhu	$4,20($16)
#nop # DEBUG: 'xori	$2,$2,0x8000' does not load from $4
xori	$2,$2,0x8000
xori	$4,$4,0x8000
subu	$4,$2,$4
lhu	$2,22($17)
#nop # DEBUG: 'lhu	$5,22($16)' does not load from $2
lhu	$5,22($16)
#nop # DEBUG: 'xori	$2,$2,0x8000' does not load from $5
xori	$2,$2,0x8000
xori	$5,$5,0x8000
jal	distance_2d
subu	$5,$2,$5

li	$3,-2146959360			# 0x80080000
ori	$3,$3,0xfc3c
lw	$4,52($16)
#nop # DEBUG: 'lw	$3,0($3)' does not load from $4
lw	$3,0($3)
nop # DEBUG: Reuse of '$3'. 'mult	$3,$2' does not use $at
mult	$3,$2
li	$6,-2147483648			# 0x80000000
li	$2,0x00280000		# 2621440
lhu	$3,90($17)
#nop # DEBUG: 'addu	$4,$4,$2' does not load from $3
addu	$4,$4,$2
xori	$3,$3,0x8000
addu	$3,$3,$18
addu	$3,$3,$19
mflo	$10
subu	$5,$4,$10
srl	$4,$5,16
srl	$2,$5,31
subu	$2,$0,$2
sll	$2,$2,16
or	$4,$4,$2
lhu	$2,88($17)
#nop # DEBUG: 'xor	$4,$4,$6' does not load from $2
xor	$4,$4,$6
xori	$2,$2,0x8000
addu	$7,$2,$18
xor	$2,$3,$6
sltu	$2,$4,$2
beq	$2,$0,$L39
xor	$2,$7,$6

sll	$5,$3,16
$L39:
sltu	$2,$2,$4
beq	$2,$0,$L40
srl	$3,$5,16

sll	$5,$7,16
srl	$3,$5,16
$L40:
srl	$2,$5,31
subu	$2,$0,$2
sll	$2,$2,16
or	$7,$3,$2
lw	$4,64($17)
#nop # DEBUG: 'xor	$2,$5,$6' does not load from $4
xor	$2,$5,$6
sh	$7,106($17)
xor	$3,$4,$6
sltu	$2,$2,$3
beq	$2,$0,$L30
subu	$2,$4,$5

srl	$3,$2,16
srl	$2,$2,31
subu	$2,$0,$2
sll	$2,$2,16
j	$L33
or	$3,$3,$2

$L30:
subu	$2,$5,$4
srl	$3,$2,16
srl	$2,$2,31
subu	$2,$0,$2
sll	$2,$2,16
or	$3,$3,$2
sw	$5,52($17)
sw	$5,64($17)
sh	$7,24($17)
$L33:
lhu	$2,86($17)
nop # DEBUG: Reuse of '$2'. 'addu	$2,$2,$3' does not use $at
addu	$2,$2,$3
sh	$2,86($17)
$L16:
jal	collision_check
addu	$4,$17,$zero

addu	$3,$2,$zero
li	$2,0x00000001		# 1
bne	$fp,$2,$L36
nop  # DEBUG: branch/jump
sh	$19,86($17)
sw	$20,64($17)
$L36:
sh	$21,88($17)
sh	$22,90($17)
sh	$23,18($17)
lw	$2,56($17)
nop # DEBUG: Reuse of '$2'. 'sw	$2,44($17)' does not use $at
sw	$2,44($17)
lw	$2,60($17)
nop # DEBUG: Reuse of '$2'. 'sw	$2,48($17)' does not use $at
sw	$2,48($17)
lw	$2,64($17)
nop # DEBUG: Reuse of '$2'. 'sw	$2,52($17)' does not use $at
sw	$2,52($17)
lhu	$2,58($17)
nop # DEBUG: Reuse of '$2'. 'sh	$2,20($17)' does not use $at
sh	$2,20($17)
lhu	$2,62($17)
nop # DEBUG: Reuse of '$2'. 'sh	$2,22($17)' does not use $at
sh	$2,22($17)
lhu	$2,66($17)
nop # DEBUG: Reuse of '$2'. 'sh	$2,24($17)' does not use $at
sh	$2,24($17)
andi	$2,$3,0xffff
bne	$2,$0,$L37
li	$2,0x00000001		# 1

addu	$2,$0,$zero
lw	$3,4($17)
#nop # DEBUG: 'li	$4,0x00020000		# 131072' does not load from $3
li	$4,0x00020000		# 131072
or	$3,$3,$4
sw	$3,4($17)
$L37:
lw	$31,52($sp)
#nop # DEBUG: 'lw	$fp,48($sp)' does not load from $31
lw	$fp,48($sp)
#nop # DEBUG: 'lw	$23,44($sp)' does not load from $fp
lw	$23,44($sp)
#nop # DEBUG: 'lw	$22,40($sp)' does not load from $23
lw	$22,40($sp)
#nop # DEBUG: 'lw	$21,36($sp)' does not load from $22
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
#nop # DEBUG: 'addu	$sp,$sp,56' does not load from $16
addu	$sp,$sp,56
j	$31
nop  # DEBUG: branch/jump
.end	auto_func_80023818
