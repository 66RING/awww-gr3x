@ 由 tools/build_c13.py 从 src/gb12.c 生成，别手改。clang 参数：-target armv7a-none-eabi -mcpu=cortex-a7 -marm -mfloat-abi=soft -O2 -ffreestanding -fno-builtin -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-exceptions -fropi -fno-stack-protector -fomit-frame-pointer -fno-common -Wall -Wextra -Werror -mno-unaligned-access
    .arm
    .arch_extension idiv                @ Cortex-A7 有硬件除法（原厂固件里也用 udiv / sdiv）
	.globl	gb_extract                      @ -- Begin function gb_extract
	.p2align	2
	.type	gb_extract,%function
gb_extract:                             @ @gb_extract
@ %bb.0:
	push	{r4, r5, r6, r7, r8, r9, r10, r11, lr}
	sub	sp, sp, #4
	mov	r11, #0
	cmp	r1, #4
	blo	.Lg12BB0_3
@ %bb.1:
	cmp	r1, r2
	bhi	.Lg12BB0_3
@ %bb.2:
	ldrb	r3, [r0]
	cmp	r3, #255
	ldrbeq	r3, [r0, #1]
	cmpeq	r3, #216
	beq	.Lg12BB0_4
.Lg12BB0_3:
	mov	r0, r11
	add	sp, sp, #4
	pop	{r4, r5, r6, r7, r8, r9, r10, r11, pc}
.Lg12BB0_4:
	cmp	r1, #6
	blo	.Lg12BB0_3
@ %bb.5:
	mov	r6, #2
	mov	r9, #6
	b	.Lg12BB0_8
.Lg12BB0_6:                                @   in Loop: Header=BB0_8 Depth=1
	add	r3, r5, #4
	ldrb	r4, [r3]
	cmp	r4, #82
	ldrbeq	r4, [r5, #5]
	cmpeq	r4, #73
	beq	.Lg12BB0_18
.Lg12BB0_7:                                @   in Loop: Header=BB0_8 Depth=1
	add	r9, r6, #4
	cmp	r9, r1
	bhi	.Lg12BB0_3
.Lg12BB0_8:                                @ =>This Inner Loop Header: Depth=1
	mov	r5, r0
	ldrb	r3, [r5, r6]!
	cmp	r3, #255
	bne	.Lg12BB0_3
@ %bb.9:                                @   in Loop: Header=BB0_8 Depth=1
	mov	r7, r6
	add	r6, r6, #1
	ldrb	r4, [r0, r6]
	mvn	r3, r4
	tst	r3, #255
	beq	.Lg12BB0_7
@ %bb.10:                               @   in Loop: Header=BB0_8 Depth=1
	ldrb	r12, [r5, #2]
	ldrb	r8, [r5, #3]
	orr	lr, r8, r12, lsl #8
	cmp	lr, #2
	blo	.Lg12BB0_3
@ %bb.11:                               @   in Loop: Header=BB0_8 Depth=1
	add	r3, r7, lr
	add	r6, r3, #2
	cmp	r6, r1
	bhi	.Lg12BB0_3
@ %bb.12:                               @   in Loop: Header=BB0_8 Depth=1
	uxtb	r3, r4
	cmp	r3, #231
	bne	.Lg12BB0_14
@ %bb.13:                               @   in Loop: Header=BB0_8 Depth=1
	sub	r10, lr, #2
	cmp	r10, #7
	bhs	.Lg12BB0_6
.Lg12BB0_14:                               @   in Loop: Header=BB0_8 Depth=1
	cmp	r3, #218
	beq	.Lg12BB0_22
@ %bb.15:                               @   in Loop: Header=BB0_8 Depth=1
	and	r3, r4, #240
	cmp	r3, #192
	bne	.Lg12BB0_7
@ %bb.16:                               @   in Loop: Header=BB0_8 Depth=1
	mvn	r3, #195
	uxtab	r3, r3, r4
	cmp	r3, #8
	bhi	.Lg12BB0_22
@ %bb.17:                               @   in Loop: Header=BB0_8 Depth=1
	mov	r7, #1
	movw	r5, #273
	tst	r5, r7, lsl r3
	bne	.Lg12BB0_7
	b	.Lg12BB0_22
.Lg12BB0_18:                               @   in Loop: Header=BB0_8 Depth=1
	ldrb	r4, [r5, #6]
	cmp	r4, #67
	ldrbeq	r4, [r5, #7]
	cmpeq	r4, #79
	bne	.Lg12BB0_7
@ %bb.19:                               @   in Loop: Header=BB0_8 Depth=1
	ldrb	r4, [r5, #8]
	cmp	r4, #72
	ldrbeq	r4, [r5, #9]
	cmpeq	r4, #0
	bne	.Lg12BB0_7
@ %bb.20:
	cmp	r10, #9
	blo	.Lg12BB0_3
@ %bb.21:
	sub	r6, lr, #8
	str	r0, [sp]                        @ 4-byte Spill
	lsl	r2, r12, #8
	mov	r0, #6
	b	.Lg12BB0_26
.Lg12BB0_22:
	cmp	r1, r2
	bne	.Lg12BB0_24
@ %bb.23:
	add	r2, r0, r1
	ldrb	r3, [r2, #-2]
	cmp	r3, #255
	ldrbeq	r2, [r2, #-1]
	cmpeq	r2, #217
	beq	.Lg12BB0_32
.Lg12BB0_24:
	mov	r11, #0
	b	.Lg12BB0_3
.Lg12BB0_25:                               @   in Loop: Header=BB0_26 Depth=1
	sub	r6, r6, #1
	add	r0, r5, #1
	add	r1, r5, #4
	cmp	r1, r10
	bhi	.Lg12BB0_3
.Lg12BB0_26:                               @ =>This Inner Loop Header: Depth=1
	mov	r1, r3
	mov	r5, r0
	ldrb	r0, [r1, r0]!
	cmp	r0, #255
	bne	.Lg12BB0_25
@ %bb.27:                               @   in Loop: Header=BB0_26 Depth=1
	ldrb	r0, [r1, #1]
	cmp	r0, #216
	ldrbeq	r0, [r1, #2]
	cmpeq	r0, #255
	bne	.Lg12BB0_25
@ %bb.28:
	ldr	r0, [sp]                        @ 4-byte Reload
	add	r3, r5, #4
	cmp	r10, r3
	blo	.Lg12BB0_3
@ %bb.29:
	add	r7, r0, r7
	add	r0, r2, r8
	add	r2, r0, #1
	mov	r4, #0
	mov	r11, #0
.Lg12BB0_30:                               @ =>This Inner Loop Header: Depth=1
	add	r0, r7, r2
	ldrb	r0, [r0, #-1]
	cmp	r0, #255
	ldrbeq	r0, [r7, r2]
	cmpeq	r0, #217
	beq	.Lg12BB0_33
@ %bb.31:                               @   in Loop: Header=BB0_30 Depth=1
	sub	r0, r2, #1
	sub	r2, r2, #4
	add	r4, r4, #1
	cmp	r2, r3
	mov	r2, r0
	bhs	.Lg12BB0_30
	b	.Lg12BB0_3
.Lg12BB0_32:
	mov	r11, r1
	bl	is_gb_jpeg
	cmp	r0, #0
	moveq	r11, #0
	b	.Lg12BB0_3
.Lg12BB0_33:
	sub	r7, r6, r4
	mov	r0, r1
	mov	r1, r7
	bl	is_gb_jpeg
	mov	r11, #0
	cmp	r6, r4
	beq	.Lg12BB0_3
@ %bb.34:
	cmp	r0, #0
	ldr	r0, [sp]                        @ 4-byte Reload
	beq	.Lg12BB0_3
@ %bb.35:
	add	r0, r0, r9
	mov	r1, r7
.Lg12BB0_36:                               @ =>This Inner Loop Header: Depth=1
	ldr	r2, [sp]                        @ 4-byte Reload
	subs	r1, r1, #1
	ldrb	r3, [r0, r5]
	add	r0, r0, #1
	strb	r3, [r2], #1
	str	r2, [sp]                        @ 4-byte Spill
	bne	.Lg12BB0_36
@ %bb.37:
	mov	r11, r7
	b	.Lg12BB0_3
.Lg12func_end0:
	.size	gb_extract, .Lg12func_end0-gb_extract
                                        @ -- End function
	.p2align	2                               @ -- Begin function is_gb_jpeg
	.type	is_gb_jpeg,%function
is_gb_jpeg:                             @ @is_gb_jpeg
@ %bb.0:
	cmp	r1, #4
	blo	.Lg12BB1_2
@ %bb.1:
	ldrb	r2, [r0]
	cmp	r2, #255
	ldrbeq	r2, [r0, #1]
	cmpeq	r2, #216
	beq	.Lg12BB1_3
.Lg12BB1_2:
	mov	r0, #0
	bx	lr
.Lg12BB1_3:
	cmp	r1, #6
	blo	.Lg12BB1_2
@ %bb.4:
	push	{r4, r5, r11, lr}
	mov	r4, #2
	mov	r12, #6
	b	.Lg12BB1_6
.Lg12BB1_5:                                @   in Loop: Header=BB1_6 Depth=1
	add	r12, r2, #4
	mov	r4, r2
	cmp	r12, r1
	bhi	.Lg12BB1_18
.Lg12BB1_6:                                @ =>This Inner Loop Header: Depth=1
	mov	r3, r0
	ldrb	r2, [r3, r4]!
	cmp	r2, #255
	bne	.Lg12BB1_18
@ %bb.7:                                @   in Loop: Header=BB1_6 Depth=1
	add	r2, r4, #1
	ldrb	lr, [r0, r2]
	cmp	lr, #255
	beq	.Lg12BB1_5
@ %bb.8:                                @   in Loop: Header=BB1_6 Depth=1
	ldrb	r2, [r3, #2]
	ldrb	r5, [r3, #3]
	orr	r5, r5, r2, lsl #8
	cmp	r5, #2
	blo	.Lg12BB1_18
@ %bb.9:                                @   in Loop: Header=BB1_6 Depth=1
	add	r2, r4, r5
	add	r2, r2, #2
	cmp	r2, r1
	bhi	.Lg12BB1_18
@ %bb.10:                               @   in Loop: Header=BB1_6 Depth=1
	cmp	lr, #192
	beq	.Lg12BB1_13
@ %bb.11:                               @   in Loop: Header=BB1_6 Depth=1
	subs	r3, lr, #196
	and	r5, lr, #251
	movwne	r3, #1
	subs	r4, r5, #200
	sub	r5, lr, #193
	movwne	r4, #1
	cmp	r5, #15
	mov	r5, #0
	movwlo	r5, #1
	mov	r12, #0
	cmp	lr, #218
	beq	.Lg12BB1_19
@ %bb.12:                               @   in Loop: Header=BB1_6 Depth=1
	and	r3, r3, r4
	ands	r3, r3, r5
	beq	.Lg12BB1_5
	b	.Lg12BB1_19
.Lg12BB1_13:
	cmp	r5, #17
	blo	.Lg12BB1_18
@ %bb.14:
	ldrb	r0, [r0, r12]
	cmp	r0, #8
	bne	.Lg12BB1_18
@ %bb.15:
	ldrb	r0, [r3, #5]
	ldrb	r1, [r3, #6]
	orr	r0, r1, r0, lsl #8
	cmp	r0, #480
	bne	.Lg12BB1_18
@ %bb.16:
	ldrb	r0, [r3, #7]
	mov	r12, #0
	ldrb	r1, [r3, #8]
	orr	r0, r1, r0, lsl #8
	cmp	r0, #720
	bne	.Lg12BB1_19
@ %bb.17:
	ldrb	r0, [r3, #9]
	sub	r0, r0, #3
	clz	r0, r0
	lsr	r12, r0, #5
	b	.Lg12BB1_19
.Lg12BB1_18:
	mov	r12, #0
.Lg12BB1_19:
	pop	{r4, r5, r11, lr}
	mov	r0, r12
	bx	lr
.Lg12func_end1:
	.size	is_gb_jpeg, .Lg12func_end1-is_gb_jpeg
                                        @ -- End function
