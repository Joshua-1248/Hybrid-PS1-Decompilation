
.file	1 "/input.i"




gcc2_compiled.:
__gnu_compiled_c:
.text
.align	2
.globl	auto_func_800448cc

.text
.text
.ent	auto_func_800448cc
.set	noreorder
auto_func_800448cc:
.frame	$sp,16,$31		# vars= 0, regs= 3/0, args= 0, extra= 0
.mask	0x00070000,-8
.fmask	0x00000000,0
subu	$sp,$sp,16
li	$11,-2146893824			# 0x80090000
ori	$11,$11,0xe888
sw	$18,8($sp)
li	$18,-2146893824			# 0x80090000
ori	$18,$18,0xe78c
li	$12,0x00ff0000		# 16711680
ori	$12,$12,0xffff
li	$14,0x00000003		# 3
li	$13,0x00000040		# 64
addu	$6,$4,$6
sw	$16,0($sp)
lw	$16,32($sp)
#nop # DEBUG: 'li	$10,-16777216			# 0xff000000' does not load from $16
li	$10,-16777216			# 0xff000000
sw	$17,4($sp)
lw	$17,36($sp)
#nop # DEBUG: 'lw	$8,0($11)' does not load from $17
lw	$8,0($11)
#nop # DEBUG: 'lw	$15,40($sp)' does not load from $8
lw	$15,40($sp)
#nop # DEBUG: 'addu	$2,$8,16' does not load from $15
addu	$2,$8,16
sw	$2,0($11)
sb	$14,3($8)
sb	$13,7($8)
sb	$16,4($8)
sb	$17,5($8)
sb	$15,6($8)
sh	$4,8($8)
sh	$5,10($8)
sh	$6,12($8)
sh	$5,14($8)
lw	$9,0($18)
#nop # DEBUG: 'lw	$3,0($8)' does not load from $9
lw	$3,0($8)
#nop # DEBUG: 'lw	$2,128($9)' does not load from $3
lw	$2,128($9)
#nop # DEBUG: 'and	$3,$3,$10' does not load from $2
and	$3,$3,$10
and	$2,$2,$12
or	$3,$3,$2
sw	$3,0($8)
lw	$2,128($9)
#nop # DEBUG: 'and	$8,$8,$12' does not load from $2
and	$8,$8,$12
and	$2,$2,$10
or	$2,$2,$8
sw	$2,128($9)
lw	$3,0($11)
#nop # DEBUG: 'addu	$7,$5,$7' does not load from $3
addu	$7,$5,$7
addu	$2,$3,16
sw	$2,0($11)
sb	$14,3($3)
sb	$13,7($3)
sb	$16,4($3)
sb	$17,5($3)
sb	$15,6($3)
sh	$4,8($3)
sh	$7,10($3)
sh	$6,12($3)
sh	$7,14($3)
lw	$9,0($18)
#nop # DEBUG: 'lw	$8,0($3)' does not load from $9
lw	$8,0($3)
#nop # DEBUG: 'lw	$2,128($9)' does not load from $8
lw	$2,128($9)
#nop # DEBUG: 'and	$8,$8,$10' does not load from $2
and	$8,$8,$10
and	$2,$2,$12
or	$8,$8,$2
sw	$8,0($3)
lw	$2,128($9)
#nop # DEBUG: 'and	$3,$3,$12' does not load from $2
and	$3,$3,$12
and	$2,$2,$10
or	$2,$2,$3
sw	$2,128($9)
lw	$3,0($11)
nop # DEBUG: Reuse of '$3'. 'addu	$2,$3,16' does not use $at
addu	$2,$3,16
sw	$2,0($11)
sb	$14,3($3)
sb	$13,7($3)
sb	$16,4($3)
sb	$17,5($3)
sb	$15,6($3)
sh	$4,8($3)
sh	$5,10($3)
sh	$4,12($3)
sh	$7,14($3)
lw	$8,0($18)
#nop # DEBUG: 'lw	$4,0($3)' does not load from $8
lw	$4,0($3)
#nop # DEBUG: 'lw	$2,128($8)' does not load from $4
lw	$2,128($8)
#nop # DEBUG: 'and	$4,$4,$10' does not load from $2
and	$4,$4,$10
and	$2,$2,$12
or	$4,$4,$2
sw	$4,0($3)
lw	$2,128($8)
#nop # DEBUG: 'and	$3,$3,$12' does not load from $2
and	$3,$3,$12
and	$2,$2,$10
or	$2,$2,$3
sw	$2,128($8)
lw	$3,0($11)
nop # DEBUG: Reuse of '$3'. 'addu	$2,$3,16' does not use $at
addu	$2,$3,16
sw	$2,0($11)
sb	$14,3($3)
sb	$13,7($3)
sb	$16,4($3)
sb	$17,5($3)
sb	$15,6($3)
sh	$6,8($3)
sh	$5,10($3)
sh	$6,12($3)
sh	$7,14($3)
lw	$5,0($18)
#nop # DEBUG: 'lw	$4,0($3)' does not load from $5
lw	$4,0($3)
#nop # DEBUG: 'lw	$2,128($5)' does not load from $4
lw	$2,128($5)
#nop # DEBUG: 'and	$4,$4,$10' does not load from $2
and	$4,$4,$10
and	$2,$2,$12
or	$4,$4,$2
sw	$4,0($3)
lw	$2,128($5)
#nop # DEBUG: 'and	$3,$3,$12' does not load from $2
and	$3,$3,$12
and	$2,$2,$10
or	$2,$2,$3
sw	$2,128($5)
lw	$18,8($sp)
#nop # DEBUG: 'lw	$17,4($sp)' does not load from $18
lw	$17,4($sp)
#nop # DEBUG: 'lw	$16,0($sp)' does not load from $17
lw	$16,0($sp)
#nop # DEBUG: 'addu	$sp,$sp,16' does not load from $16
addu	$sp,$sp,16
j	$31
nop  # DEBUG: branch/jump
.end	auto_func_800448cc
